/***********************************************************************************\
* (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations       *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#pragma once

#include <Gaudi/Algorithm.h>
#include <Gaudi/Functional/utilities.h>
#include <Gaudi/Interfaces/IOptionsSvc.h>
#include <Gaudi/Property.h>
#include <GaudiKernel/EventContext.h>
#include <GaudiKernel/GaudiException.h>
#include <GaudiKernel/IRndmEngine.h>
#include <GaudiKernel/IRndmGenSvc.h>
#include <GaudiKernel/RndmGenerators.h>
#include <GaudiKernel/SmartIF.h>
#include <atomic>
#include <climits>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <limits>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

namespace Gaudi::Functional::Random {
  template <typename Base>
  class PooledRandom;

  /**
   * Opaque token identifying a named random-number input of one algorithm.
   *
   * The underlying registration index is deliberately private: seed policies
   * must use the stable stream name supplied by the owning random provider.
   */
  class RandomStream {
    std::size_t m_index;

    explicit constexpr RandomStream( std::size_t index ) noexcept : m_index{ index } {}
    constexpr std::size_t index() const noexcept { return m_index; }

    template <typename>
    friend class PooledRandom;
  };

  /**
   * Seed policy for examples and diagnostic algorithms without an event
   * identity object. It deliberately derives the seed from the scheduler's
   * event number, algorithm name, and named random stream. Production jobs
   * should instead compose a policy using their run/event identity.
   */
  template <typename Base>
  class EventContextRandomSeeds : public Base {
  public:
    using Base::Base;

    std::vector<long> getSeeds( EventContext const& context, RandomStream stream ) const {
      return { randomSeed( context.evt(), this->name(), this->randomStreamName( stream ) ), 0 };
    }

  protected:
    static long randomSeed( std::size_t event, std::string_view algorithm, std::string_view stream ) {
      std::uint64_t result = 14695981039346656037ULL; // FNV-1a offset basis
      for ( auto const part : { algorithm, std::string_view{ "/" }, stream } )
        for ( const unsigned char character : part ) result = ( result ^ character ) * 1099511628211ULL;
      for ( auto shift = 0u; shift != sizeof event * CHAR_BIT; shift += CHAR_BIT )
        result = ( result ^ ( event >> shift & UCHAR_MAX ) ) * 1099511628211ULL;
      return 1 + result % 900000000ULL;
    }
  };

  /** Adapt Gaudi's flat random engine to the C++ UniformRandomBitGenerator interface. */
  class BitGenerator {
  public:
    using result_type = std::uint32_t;

    explicit BitGenerator( IRndmEngine const& engine ) : m_engine{ &engine } {}
    // Compatibility adaptor for callers which already own a Rndm::Numbers.
    explicit BitGenerator( Rndm::Numbers const& numbers ) : m_numbers{ &numbers } {}
    static constexpr result_type min() { return 0; }
    static constexpr result_type max() { return std::numeric_limits<result_type>::max(); }
    result_type                  operator()() const {
      auto const random = m_engine ? m_engine->rndm() : m_numbers->shoot();
      return static_cast<result_type>( random * max() );
    }

  private:
    IRndmEngine const*   m_engine  = nullptr;
    Rndm::Numbers const* m_numbers = nullptr;
  };

  /** Own a standard-library distribution together with its random engine. */
  template <typename Distribution>
    requires requires( Distribution& distribution, BitGenerator& generator ) { distribution( generator ); }
  class Sampler {
  public:
    using result_type = typename Distribution::result_type;

    Sampler( BitGenerator generator, Distribution distribution )
        : m_generator{ std::move( generator ) }, m_distribution{ std::move( distribution ) } {}
    result_type operator()() const { return m_distribution( m_generator ); }

  private:
    mutable BitGenerator m_generator;
    mutable Distribution m_distribution;
  };

  namespace detail {
    // Encode components independently: A.B/C must not alias A/B.C.
    inline std::string encodeName( std::string_view name ) {
      constexpr std::string_view digits = "0123456789abcdef";
      std::string                result;
      result.reserve( 2 * name.size() );
      for ( unsigned char c : name ) {
        result += digits[c >> 4];
        result += digits[c & 15];
      }
      return result;
    }
    // Service/options setup and engine construction are cold-path operations.
    // Serialize them across pools; acquire/release of existing engines only
    // takes the corresponding pool's mutex.
    inline std::mutex serviceCreationMutex;

    class ServicePool {
      struct Entry {
        SmartIF<IRndmGenSvc> service;
        Entry*               next = nullptr;
      };
      std::mutex        m_mutex;
      std::deque<Entry> m_entries; // growth preserves pointers held by leases
      Entry*            m_available = nullptr;
      std::size_t       m_leased    = 0;
      ISvcLocator*      m_locator   = nullptr;
      std::string       m_prefix;

      void release( Entry* entry ) noexcept {
        std::lock_guard lock{ m_mutex };
        entry->next = m_available;
        m_available = entry;
        --m_leased;
      }

    public:
      // Owns exclusive engine access, independently of any distribution or
      // generator. The pool must outlive its leases.
      class Lease {
        ServicePool* m_pool;
        Entry*       m_entry;
        friend class ServicePool;
        Lease( ServicePool& pool, Entry& entry ) : m_pool{ &pool }, m_entry{ &entry } {}

      public:
        Lease( Lease const& )            = delete;
        Lease& operator=( Lease const& ) = delete;
        Lease( Lease&& other ) noexcept : m_pool{ std::exchange( other.m_pool, nullptr ) }, m_entry{ other.m_entry } {}
        ~Lease() {
          if ( m_pool ) m_pool->release( m_entry );
        }
        IRndmGenSvc* get() const { return m_entry->service.get(); }
      };

      void initialize( ISvcLocator& locator, std::string prefix ) {
        {
          std::lock_guard lock{ m_mutex };
          if ( m_leased )
            throw GaudiException{ "Cannot reinitialize an RNG pool with live leases", prefix, StatusCode::FAILURE };
          m_entries.clear();
          m_available = nullptr;
          m_locator   = &locator;
          m_prefix    = std::move( prefix );
        }
        // Validate configuration eagerly; additional engines follow demand.
        auto initial = acquire();
      }
      void finalize() {
        std::lock_guard lock{ m_mutex };
        if ( m_leased )
          throw GaudiException{ "Cannot finalize an RNG pool with live leases", m_prefix, StatusCode::FAILURE };
        m_entries.clear();
        m_available = nullptr;
        m_locator   = nullptr;
      }
      Lease acquire() {
        std::lock_guard lock{ m_mutex };
        if ( !m_locator ) throw GaudiException{ "RNG pool is not initialized", m_prefix, StatusCode::FAILURE };
        if ( !m_available ) {
          std::lock_guard creationLock{ serviceCreationMutex };
          auto            name    = m_prefix + std::to_string( m_entries.size() );
          auto&           options = m_locator->getOptsSvc();
          if ( !options.isSet( name + ".ThreadSafe" ) ) options.set( name + ".ThreadSafe", "false" );
          auto service = m_locator->service<IRndmGenSvc>( "RndmGenSvc/" + name, true );
          if ( !service || !service->engine() )
            throw GaudiException{ "Cannot initialize RNG service " + name, m_prefix, StatusCode::FAILURE };
          m_entries.push_back( { std::move( service ) } );
          m_available = &m_entries.back();
        }
        auto* entry = m_available;
        m_available = entry->next;
        ++m_leased;
        return Lease{ *this, *entry };
      }
    };

    // The framework directly calls algo(get(handle, algo, ctx)...). Conversion
    // does not shorten this temporary's full-expression lifetime: it outlives
    // operator(), including unwinding. Destroy the adapted argument before
    // returning its engine; never copy Numbers (copies share and finalize the
    // same generator).
    //
    // Keep the lease separate from the generator-owning argument: m_lease is
    // already constructed when the factory seeds the engine and creates Numbers.
    // If either operation throws, member destruction returns the engine even
    // though Argument's construction never completes. On normal destruction,
    // declaration order ensures m_argument is destroyed before m_lease.
    // Parameterizing the lease also lets alternative owners supply their own
    // acquisition/release mechanism, without depending on ServicePool.
    template <typename Lease, typename T>
    class Argument {
      Lease m_lease;
      T     m_argument;

    public:
      template <typename Factory>
      Argument( Lease lease, Factory&& factory )
          : m_lease{ std::move( lease ) }
          , m_argument{ std::invoke( std::forward<Factory>( factory ), m_lease.get() ) } {}
      Argument( Argument const& )            = delete;
      Argument& operator=( Argument const& ) = delete;
      operator T const&() const noexcept { return m_argument; }
    };
  } // namespace detail

  // Storage is independent of event slots and threads. Each live acquisition
  // owns an engine lease, seeded separately from the event and named stream.
  template <typename Base>
  class PooledRandom : public Base {
    struct Stream {
      std::string                          name;
      std::unique_ptr<detail::ServicePool> pool;
    };
    std::vector<Stream> m_streams;
    bool                m_registrationClosed = false;

  protected:
    std::string_view randomStreamName( RandomStream stream ) const { return m_streams.at( stream.index() ).name; }
    std::size_t      randomStreamCount() const { return m_streams.size(); }
    RandomStream     randomStream( std::size_t index ) const {
      static_cast<void>( m_streams.at( index ) );
      return RandomStream{ index };
    }
    std::size_t randomStreamIndex( RandomStream stream ) const {
      static_cast<void>( m_streams.at( stream.index() ) );
      return stream.index();
    }

  public:
    using Base::Base;
    RandomStream registerRandomStream( std::string name ) {
      if ( m_registrationClosed )
        throw GaudiException{ "RNG streams must be registered before initialization", this->name(),
                              StatusCode::FAILURE };
      for ( auto const& stream : m_streams )
        if ( stream.name == name ) throw GaudiException{ "Duplicate RNG input", this->name(), StatusCode::FAILURE };
      m_streams.push_back( { std::move( name ), std::make_unique<detail::ServicePool>() } );
      return RandomStream{ m_streams.size() - 1 };
    }
    StatusCode initialize() override {
      return Base::initialize().andThen( [this] {
        m_registrationClosed = true;
        auto const prefix    = "FunctionalRandom." + detail::encodeName( this->name() ) + ".";
        for ( auto& stream : m_streams )
          stream.pool->initialize( *this->serviceLocator(), prefix + detail::encodeName( stream.name ) + ".Instance" );
      } );
    }
    StatusCode finalize() override {
      for ( auto& stream : m_streams ) stream.pool->finalize();
      return Base::finalize();
    }
    auto acquireRandomService( RandomStream stream ) const { return m_streams.at( stream.index() ).pool->acquire(); }
  };

  // Opt-in storage for synchronous, non-migrating invocations. Cache one engine
  // bundle per participating thread, but keep ownership with the algorithm.
  // PooledRandom supplies initialization, stream validation and cold allocation;
  // its leases remain in the bundles until finalization. No pool mutex is taken
  // by steady-state acquisition/release. Thread churn retains bundles until then.
  template <typename Base>
  class ThreadLocalRandom : public PooledRandom<Base> {
    using Parent = PooledRandom<Base>;
    struct Entry {
      detail::ServicePool::Lease engine;
      bool                       busy = false;
    };
    using Bundle = std::vector<Entry>;
    struct Cached {
      std::size_t generation = 0;
      Bundle*     bundle     = nullptr;
    };
    inline static std::atomic<std::size_t>                                          s_generation{ 0 };
    inline static thread_local std::unordered_map<ThreadLocalRandom const*, Cached> s_cache;
    std::size_t                                                                     m_generation = 0;
    mutable std::mutex                                                              m_mutex;
    mutable std::vector<std::unique_ptr<Bundle>>                                    m_bundles;

    void clearBundles() {
      // Like initialize/finalize elsewhere, this requires quiescent workers.
      // Check all entries before releasing any storage.
      for ( auto const& bundle : m_bundles )
        for ( auto const& entry : *bundle )
          if ( entry.busy )
            throw GaudiException{ "Cannot reset thread-local RNG storage with live leases", this->name(),
                                  StatusCode::FAILURE };
      m_generation = 0;
      m_bundles.clear();
    }

  public:
    using Parent::Parent;
    class Lease {
      Entry* m_entry;
      friend class ThreadLocalRandom;
      explicit Lease( Entry& entry ) : m_entry{ &entry } { entry.busy = true; }

    public:
      Lease( Lease const& )            = delete;
      Lease& operator=( Lease const& ) = delete;
      Lease( Lease&& other ) noexcept : m_entry{ std::exchange( other.m_entry, nullptr ) } {}
      ~Lease() {
        if ( m_entry ) m_entry->busy = false;
      }
      IRndmGenSvc* get() const { return m_entry->engine.get(); }
    };

    StatusCode initialize() override {
      clearBundles();
      return Parent::initialize().andThen( [this] {
        // A new generation also distinguishes a new algorithm at a reused address.
        // TLS caches never own or dereference old bundles before checking it.
        m_generation = 1 + s_generation.fetch_add( 1, std::memory_order_relaxed );
      } );
    }
    StatusCode finalize() override {
      clearBundles();
      return Parent::finalize();
    }
    Lease acquireRandomService( RandomStream stream ) const {
      if ( !m_generation )
        throw GaudiException{ "Thread-local RNG storage is not initialized", this->name(), StatusCode::FAILURE };
      auto& cached = s_cache[this];
      if ( cached.generation != m_generation ) {
        std::lock_guard lock{ m_mutex };
        auto            bundle = std::make_unique<Bundle>();
        bundle->reserve( this->randomStreamCount() );
        for ( std::size_t i = 0; i < this->randomStreamCount(); ++i )
          bundle->push_back( { Parent::acquireRandomService( this->randomStream( i ) ) } );
        auto* storage = bundle.get();
        m_bundles.push_back( std::move( bundle ) );
        cached = { m_generation, storage };
      }
      auto& entry = cached.bundle->at( this->randomStreamIndex( stream ) );
      // Thread affinity alone does not exclude nested/reentrant invocation.
      // Fail before reseeding an engine still used by an outer invocation.
      if ( entry.busy )
        throw GaudiException{ "Nested acquisition of a thread-local RNG stream", this->name(), StatusCode::FAILURE };
      return Lease{ entry };
    }
  };

  namespace detail {
    // Own the polymorphic parameter using the existing clone() contract rather
    // than maintaining a closed variant listing every supported distribution.
    // Copying a constructor specification copies its parameters, not RNG state.
    class Distribution {
      std::unique_ptr<IRndmGen::Param> m_parameter;

    public:
      Distribution( IRndmGen::Param const& parameter ) : m_parameter{ parameter.clone() } {}
      Distribution( Distribution const& other ) : Distribution{ *other.m_parameter } {}
      Distribution( Distribution&& ) = default;
      Distribution& operator=( Distribution other ) {
        m_parameter.swap( other.m_parameter );
        return *this;
      }
      IRndmGen::Param const& parameter() const { return *m_parameter; }
      Rndm::Numbers          operator()( IRndmGenSvc* service ) const { return Rndm::Numbers{ service, parameter() }; }
    };

    template <typename T>
    struct PropertyBuilder {
      std::string name;
      T           value;
      std::string doc{};
    };

    struct DistributionProperties {
      // Properties are registered by address. Heap storage keeps those addresses
      // stable even when the handle is moved into its input tuple.
      std::vector<std::unique_ptr<Gaudi::Details::PropertyBase>> properties;
      std::function<Rndm::Numbers( IRndmGenSvc* )>               make;

      Rndm::Numbers operator()( IRndmGenSvc* service ) const { return make( service ); }

      template <typename T>
      Gaudi::Property<T> const* add( Gaudi::Algorithm& owner, PropertyBuilder<T> const& specification ) {
        auto property =
            std::make_unique<Gaudi::Property<T>>( &owner, specification.name, specification.value, specification.doc );
        auto* result = property.get();
        properties.push_back( std::move( property ) );
        return result;
      }
    };
    using PropertyConfiguration = std::function<DistributionProperties( Gaudi::Algorithm& )>;

    template <typename D>
    struct StandardDistributionProperties {
      std::vector<std::unique_ptr<Gaudi::Details::PropertyBase>> properties;
      std::function<D()>                                         make;

      D operator()() const { return make(); }

      template <typename T>
      Gaudi::Property<T> const* add( Gaudi::Algorithm& owner, PropertyBuilder<T> const& specification ) {
        auto property =
            std::make_unique<Gaudi::Property<T>>( &owner, specification.name, specification.value, specification.doc );
        auto* result = property.get();
        properties.push_back( std::move( property ) );
        return result;
      }
    };

    template <typename D>
    using StandardDistributionConfiguration = std::function<StandardDistributionProperties<D>( Gaudi::Algorithm& )>;

    template <typename T>
    struct InputHandleFor;
  } // namespace detail

  // Explicit value types determine the property types, independently of defaults.
  // Specifications own their names, defaults and optional documentation.
  // Register properties on the handle's owner, then read their configured values
  // during acquisition. No access to uninitialized derived-algorithm members.
  template <std::derived_from<IRndmGen::Param> D, typename... T>
    requires std::constructible_from<D, T const&...> && ( std::copy_constructible<T> && ... )
  detail::PropertyConfiguration configurable( std::type_identity_t<detail::PropertyBuilder<T>>... parameters ) {
    return [specifications = std::tuple{ std::move( parameters )... }]( Gaudi::Algorithm& owner ) {
      detail::DistributionProperties result;
      result.properties.reserve( sizeof...( T ) );
      auto properties = std::apply(
          [&]( auto const&... specification ) { return std::tuple{ result.add( owner, specification )... }; },
          specifications );
      // Borrow only the property objects owned above, never an algorithm member.
      // Concurrent acquisition reads configuration; each call owns its parameters.
      // Construct the generator directly from stack parameters: the service owns
      // its parameter copy, so no intermediate Distribution clone is needed.
      result.make = [properties]( IRndmGenSvc* service ) -> Rndm::Numbers {
        return std::apply(
            [service]( auto const*... property ) {
              return Rndm::Numbers{ service, D{ property->value()... } };
            },
            properties );
      };
      return result;
    };
  }

  // Standard-library distributions use the same property recipe. Their random
  // engine is provided separately by the handle, so no Rndm distribution is
  // constructed as an implementation detail.
  template <typename D, typename... T>
    requires( !std::derived_from<D, IRndmGen::Param> &&
              requires( D& distribution, BitGenerator& generator ) { distribution( generator ); } &&
              std::constructible_from<D, T const&...> && ( std::copy_constructible<T> && ... ) )
  detail::StandardDistributionConfiguration<D>
  configurable( std::type_identity_t<detail::PropertyBuilder<T>>... parameters ) {
    return [specifications = std::tuple{ std::move( parameters )... }]( Gaudi::Algorithm& owner ) {
      detail::StandardDistributionProperties<D> result;
      result.properties.reserve( sizeof...( T ) );
      auto properties = std::apply(
          [&]( auto const&... specification ) { return std::tuple{ result.add( owner, specification )... }; },
          specifications );
      result.make = [properties] {
        return std::apply( []( auto const*... property ) { return D{ property->value()... }; }, properties );
      };
      return result;
    };
  }

  // A real RndmGenSvc-backed provider, configured with fixed parameters or
  // handle-owned properties. No global specialization of Rndm::Numbers.
  // Its {name, configuration} specification names a stream and specifies its
  // distribution; unlike a TES handle's {property name, default location},
  // the stream name does not declare a property. Only configurable(...) recipes
  // explicitly request distribution-parameter properties. The framework supplies
  // the owner and forwards the specification to the handle constructor.
  // Owner contract:
  // - registerRandomStream(name) registers an input during construction;
  // - acquireRandomService(stream) returns an owning lease with get() providing
  //   an initialized service whose engine is exclusive until lease destruction;
  // - getSeeds(ctx, stream) supplies reproducible, stream-specific seeds.
  //   The stream is the token returned by registerRandomStream(name); the owner
  //   maps it to a stable identity rather than seeding from registration order.
  // The owner controls service lifetime and the experiment's run/event seed policy.
  // Property configuration must remain immutable during concurrent execution.
  struct RandomServiceHandle {
    using configuration_type = std::variant<detail::Distribution, detail::PropertyConfiguration>;
    std::variant<detail::Distribution, detail::DistributionProperties> distribution;
    RandomStream                                                       stream;
    template <typename Owner>
    RandomServiceHandle( std::tuple<Owner, std::string, configuration_type> args )
        : distribution{ std::visit(
              [owner = std::get<0>( args )]( auto&& specification ) -> decltype( distribution ) {
                if constexpr ( requires { specification( *owner ); } )
                  return specification( *owner );
                else
                  return std::move( specification );
              },
              std::move( std::get<2>( args ) ) ) }
        , stream{ std::get<0>( args )->registerRandomStream( std::get<1>( args ) ) } {}
  };

  template <typename Owner>
    requires requires( Owner const& owner, EventContext const& ctx, RandomStream stream ) {
      { owner.getSeeds( ctx, stream ) } -> std::convertible_to<std::vector<long>>;
    }
  auto get( RandomServiceHandle const& handle, Owner const& owner, EventContext const& ctx ) {
    using Lease = decltype( owner.acquireRandomService( handle.stream ) );
    return detail::Argument<Lease, Rndm::Numbers>{
        owner.acquireRandomService( handle.stream ), [&]( IRndmGenSvc* service ) {
          auto* engine = service->engine();
          if ( !engine ) throw GaudiException{ "No random-number engine", owner.name(), StatusCode::FAILURE };
          engine->setSeeds( owner.getSeeds( ctx, handle.stream ) )
              .orThrow( "Cannot seed the random-number service", owner.name() );
          return std::visit( [service]( auto const& configured ) { return configured( service ); },
                             handle.distribution );
        } };
  }

  struct RandomEngineHandle {
    // Functional input specifications carry a name and a configuration value.
    // A raw engine has no configuration, so use the standard empty value.
    using configuration_type = std::monostate;
    RandomStream stream;

    template <typename Owner>
    RandomEngineHandle( std::tuple<Owner, std::string, configuration_type> args )
        : stream{ std::get<0>( args )->registerRandomStream( std::get<1>( args ) ) } {}
  };

  template <typename Owner>
    requires requires( Owner const& owner, EventContext const& ctx, RandomStream stream ) {
      { owner.getSeeds( ctx, stream ) } -> std::convertible_to<std::vector<long>>;
    }
  auto get( RandomEngineHandle const& handle, Owner const& owner, EventContext const& ctx ) {
    using Lease = decltype( owner.acquireRandomService( handle.stream ) );
    return detail::Argument<Lease, BitGenerator>{
        owner.acquireRandomService( handle.stream ), [&]( IRndmGenSvc* service ) {
          auto* engine = service->engine();
          if ( !engine ) throw GaudiException{ "No random-number engine", owner.name(), StatusCode::FAILURE };
          engine->setSeeds( owner.getSeeds( ctx, handle.stream ) )
              .orThrow( "Cannot seed the random-number service", owner.name() );
          return BitGenerator{ *engine };
        } };
  }

  template <typename D>
    requires requires( D& distribution, BitGenerator& generator ) { distribution( generator ); }
  struct StandardDistributionHandle {
    using configuration_type = std::variant<D, detail::StandardDistributionConfiguration<D>>;
    std::variant<D, detail::StandardDistributionProperties<D>> distribution;
    RandomStream                                               stream;

    template <typename Owner>
    StandardDistributionHandle( std::tuple<Owner, std::string, configuration_type> args )
        : distribution{ std::visit(
              [owner = std::get<0>( args )]( auto&& specification ) -> decltype( distribution ) {
                if constexpr ( std::same_as<std::remove_cvref_t<decltype( specification )>, D> )
                  return std::move( specification );
                else
                  return specification( *owner );
              },
              std::move( std::get<2>( args ) ) ) }
        , stream{ std::get<0>( args )->registerRandomStream( std::get<1>( args ) ) } {}
  };

  template <typename D, typename Owner>
    requires requires( D& distribution, BitGenerator& generator ) { distribution( generator ); } &&
             requires( Owner const& owner, EventContext const& ctx, RandomStream stream ) {
               { owner.getSeeds( ctx, stream ) } -> std::convertible_to<std::vector<long>>;
             }
  auto get( StandardDistributionHandle<D> const& handle, Owner const& owner, EventContext const& ctx ) {
    using Lease = decltype( owner.acquireRandomService( handle.stream ) );
    return detail::Argument<Lease, Sampler<D>>{
        owner.acquireRandomService( handle.stream ), [&]( IRndmGenSvc* service ) {
          auto* engine = service->engine();
          if ( !engine ) throw GaudiException{ "No random-number engine", owner.name(), StatusCode::FAILURE };
          engine->setSeeds( owner.getSeeds( ctx, handle.stream ) )
              .orThrow( "Cannot seed the random-number service", owner.name() );
          auto distribution = std::visit(
              []( auto const& configured ) -> D {
                if constexpr ( std::same_as<std::remove_cvref_t<decltype( configured )>, D> )
                  return configured;
                else
                  return configured();
              },
              handle.distribution );
          return Sampler<D>{ BitGenerator{ *engine }, std::move( distribution ) };
        } };
  }

  struct RandomServiceArguments {
    template <typename T>
    using InputHandle = typename detail::InputHandleFor<std::remove_cvref_t<T>>::type;
  };

  /** Compose random-service arguments with a deterministic seed provider.
   *
   * SeedProvider is a CRTP-style mixin defining
   * `getSeeds(EventContext const&, RandomStream) const`.
   */
  template <template <typename> class SeedProvider>
  using usesSeededRndmNumbers =
      Gaudi::Functional::Traits::use_<RandomServiceArguments,
                                      Gaudi::Functional::Traits::ExtendBaseClass_t<PooledRandom>,
                                      Gaudi::Functional::Traits::ExtendBaseClass_t<SeedProvider>>;

  /// Default for examples and diagnostics without a domain event-identity object.
  template <template <typename> class SeedProvider = EventContextRandomSeeds>
  using usesEventContextRndmNumbers = usesSeededRndmNumbers<SeedProvider>;

  namespace detail {
    template <>
    struct InputHandleFor<Rndm::Numbers> {
      using type = RandomServiceHandle;
    };
    template <>
    struct InputHandleFor<BitGenerator> {
      using type = RandomEngineHandle;
    };
    template <typename D>
      requires requires( D& distribution, BitGenerator& generator ) { distribution( generator ); }
    struct InputHandleFor<Sampler<D>> {
      using type = StandardDistributionHandle<D>;
    };
  } // namespace detail
} // namespace Gaudi::Functional::Random
