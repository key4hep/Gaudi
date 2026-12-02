/***********************************************************************************\
* (c) Copyright 1998-2026 CERN for the benefit of the LHCb and ATLAS collaborations *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#include <Gaudi/Accumulators.h>
#include <Gaudi/Arena/Monotonic.h>
#include <Gaudi/cxx/SynchronizedValue.h>
#include <GaudiKernel/ConcurrencyFlags.h>
#include <GaudiKernel/IConversionSvc.h>
#include <GaudiKernel/IDataManagerSvc.h>
#include <GaudiKernel/IDataProviderSvc.h>
#include <GaudiKernel/IDataStoreAgent.h>
#include <GaudiKernel/IHiveWhiteBoard.h>
#include <GaudiKernel/IOpaqueAddress.h>
#include <GaudiKernel/IRegistry.h>
#include <GaudiKernel/Service.h>
#include <GaudiKernel/StringKey.h>
#include <GaudiKernel/System.h>
#include <atomic>
#include <fmt/format.h>
#include <tbb/enumerable_thread_specific.h>

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iterator>
#include <mutex>
#include <set>
#include <stdexcept>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {
  bool inSubTree( std::string_view path, std::string_view top ) {
    return top.empty() || path == top ||
           ( path.size() > top.size() && path.starts_with( top ) && path[top.size()] == '/' );
  }

  struct LoadFactorVerifier {
    void operator()( float value ) const {
      if ( !std::isfinite( value ) || value <= 0 )
        throw std::invalid_argument{ "StoreMaxLoadFactor must be finite and positive" };
    }
  };

  using LocalArena = Gaudi::Arena::Monotonic<>;

  template <typename T>
  using LocalAlloc = Gaudi::Allocator::MonotonicArena<T>;

  class Entry final : public IRegistry {
    std::unique_ptr<DataObject>        m_data;
    std::unique_ptr<IOpaqueAddress>    m_addr;
    std::string_view                   m_path;
    mutable std::optional<std::string> m_identifier;
    IDataProviderSvc*                  m_svc;

  public:
    Entry( std::string_view id, IDataProviderSvc* svc ) noexcept : m_path{ id }, m_svc{ svc } {}
    Entry( const Entry& )                = delete;
    Entry& operator=( const Entry& rhs ) = delete;
    Entry( Entry&& rhs )                 = delete;
    Entry& operator=( Entry&& rhs )      = delete;

    // required by IRegistry...
    unsigned long    addRef() override { return -1; }
    unsigned long    release() override { return -1; }
    const name_type& name() const override {
      // should really be from last '/' onward...
      if ( !m_identifier ) m_identifier.emplace( m_path );
      return *m_identifier;
    }
    const id_type& identifier() const override {
      if ( !m_identifier ) m_identifier.emplace( m_path );
      return *m_identifier;
    }
    void              setIdentifier( std::string_view id ) noexcept { m_path = id; }
    std::string_view  identifierView() const { return m_path; }
    IDataProviderSvc* dataSvc() const override { return m_svc; }
    DataObject*       object() const override { return m_data.get(); }
    void              releaseObject() noexcept {
      if ( auto* object = m_data.release() ) object->setRegistry( nullptr );
    }
    void fillDirectory( std::unique_ptr<DataObject> object ) {
      assert( !m_data );
      m_data = std::move( object );
      if ( m_data ) m_data->setRegistry( this );
    }
    IOpaqueAddress* address() const override { return m_addr.get(); }
    void            setAddress( IOpaqueAddress* iAddr ) override {
      m_addr.reset( iAddr );
      if ( m_addr ) m_addr->setRegistry( this );
    }
  };

  using UnorderedMap = std::unordered_map<std::string_view, Entry, Gaudi::StringKeyHash, std::equal_to<>,
                                          LocalAlloc<std::pair<const std::string_view, Entry>>>;
  class Store {
    LocalArena  m_resource;
    std::size_t m_est_size;
    // Optional purely to make [re]construction simpler, should "always" be valid
    std::optional<UnorderedMap> m_store;
    IDataProviderSvc*           m_svc;

    std::string_view copyKey( std::string_view key ) {
      if ( key.empty() ) return {};
      // The arena owns these immutable bytes until reset, after the map is destroyed.
      auto* data = reinterpret_cast<char*>( m_resource.allocate<alignof( char )>( key.size() ) );
      std::copy( key.begin(), key.end(), data );
      return { data, key.size() };
    }

  public:
    Store( std::size_t est_size, std::size_t pool_size, IDataProviderSvc* svc, float maxLoadFactor )
        : m_resource{ pool_size }, m_est_size{ est_size }, m_svc{ svc } {
      reset( maxLoadFactor );
    }
    [[nodiscard]] std::size_t size() const { return m_store->size(); }
    [[nodiscard]] std::size_t used_bytes() const noexcept { return m_resource.size(); }
    [[nodiscard]] std::size_t used_blocks() const noexcept { return m_resource.num_blocks(); }
    [[nodiscard]] std::size_t used_buckets() const { return m_store->bucket_count(); }
    [[nodiscard]] std::size_t num_allocations() const noexcept { return m_resource.num_allocations(); }
    [[nodiscard]] float       max_load_factor() const noexcept { return m_store->max_load_factor(); }

    void reset( float maxLoadFactor ) {
      LoadFactorVerifier{}( maxLoadFactor );
      m_store.reset();                            // kill the old map
      m_resource.reset();                         // tell the memory pool it can start re-using its resources
      m_store.emplace( m_est_size, &m_resource ); // initialise the new map with a sane number of buckets
      m_store->max_load_factor( maxLoadFactor );
    }

    // Ownership transfers only when insertion succeeds. Existing entries are never replaced.
    std::pair<Entry*, bool> put( std::string_view key, DataObject* data, IOpaqueAddress* addr = nullptr ) {
      auto [i, inserted] = m_store->try_emplace( copyKey( key ), std::string_view{}, m_svc );
      if ( inserted ) {
        i->second.setIdentifier( i->first );
        i->second.fillDirectory( std::unique_ptr<DataObject>{ data } );
        if ( addr ) i->second.setAddress( addr );
      }
      return { &i->second, inserted };
    }
    DataObject* get( std::string_view k ) noexcept {
      const Entry* d = find( k );
      return d ? d->object() : nullptr;
    }
    const DataObject* get( std::string_view k ) const noexcept {
      const Entry* d = find( k );
      return d ? d->object() : nullptr;
    }
    const Entry* find( std::string_view k ) const noexcept {
      auto i = m_store->find( k );
      return i != m_store->end() ? &( i->second ) : nullptr;
    }

    [[nodiscard]] auto begin() const noexcept { return m_store->begin(); }
    [[nodiscard]] auto end() const noexcept { return m_store->end(); }
    auto               extractSubTree( std::string_view key ) {
      auto i = m_store->find( key );
      if ( i == m_store->end() ) return UnorderedMap::node_type{};
      auto node = m_store->extract( i );
      // Retain the path and registry while erasing descendants, without copying the path.
      const std::string_view path = node.key();
      erase_if( [path]( const auto& child ) { return inSubTree( child.first, path ); } );
      return node;
    }
    bool unregisterObject( std::string_view key ) {
      auto node = extractSubTree( key );
      if ( node.empty() ) return false;
      node.mapped().releaseObject();
      return true;
    }
    bool erase( std::string_view key ) { return !extractSubTree( key ).empty(); }
    template <typename Predicate>
    void erase_if( Predicate p ) {
      auto i   = m_store->begin();
      auto end = m_store->end();
      while ( i != end ) {
        if ( std::invoke( p, std::as_const( *i ) ) )
          i = m_store->erase( i );
        else
          ++i;
      }
    }
  };

  StatusCode dummy( const std::string& s ) {
    std::string trace;
    System::backTrace( trace, 6, 2 );
    throw std::logic_error{ "Unsupported Function Called: " + s + "\n" + trace };
    return StatusCode::FAILURE;
  }

  std::string_view normalize_path( std::string_view path, std::string_view prefix ) {
    if ( inSubTree( path, prefix ) ) path.remove_prefix( prefix.size() );
    if ( !path.empty() && path.front() == '/' ) path.remove_prefix( 1 );
    return path;
  }

  std::unique_ptr<DataObject> createObj( IConversionSvc& cnv, IOpaqueAddress& addr ) {
    DataObject* pObject = nullptr;
    auto        status  = cnv.createObj( &addr, pObject ); // Call data loader
    auto        object  = std::unique_ptr<DataObject>( pObject );
    if ( status.isFailure() ) object.reset();
    return object;
  }

  // HiveWhiteBoard helpers
  struct Partition final {
    // Use optional to allow re-constructing in-place without an ugly
    // exception-unsafe placement-new conconction, and also to make it easier
    // to pass constructor arguments to Store.
    std::optional<Store> store;
    int                  eventNumber = -1;
    std::string          onlyThisID;
  };

  using SynchronizedPartition = Gaudi::cxx::SynchronizedValue<Partition, std::recursive_mutex>;

  std::atomic<std::size_t> nextSelectionID{ 1 };
  struct CurrentPartition {
    std::size_t            id        = 0;
    SynchronizedPartition* partition = nullptr;
  };
  thread_local CurrentPartition currentPartition;

} // namespace

/**
 * @class EvtStoreSvc
 *
 * Use a minimal event store implementation, and adds
 * everything required to satisfy the IDataProviderSvc, IDataManagerSvc and IHiveWhiteBoard
 * interfaces by throwing exceptions except when the functionality is really needed...
 *
 * @author Gerhard Raven
 * @version 1.0
 */
class GAUDI_API EvtStoreSvc : public extends<Service, IDataProviderSvc, IDataManagerSvc, IHiveWhiteBoard,
                                             Gaudi::Concurrency::ConcurrencyManager> {
#if defined( BUILD_UNIT_TESTS )
  friend struct TestStore;
#endif
  // Cache the most recently used service in TLS: lookup/retrieval need no ETS lookup.
  // Unique IDs prevent a stale cache matching a newly constructed service at the same address.
  std::size_t                                             m_selectionID = nextSelectionID.fetch_add( 1 );
  tbb::enumerable_thread_specific<SynchronizedPartition*> m_current{ nullptr };

  SynchronizedPartition* selectedPartition() {
    if ( currentPartition.id != m_selectionID ) currentPartition = { m_selectionID, m_current.local() };
    return currentPartition.partition;
  }

  void resetSelection() {
    m_current.clear();
    m_selectionID = nextSelectionID.fetch_add( 1 );
  }
  template <typename Fun>
  auto with_current_partition( Fun&& f ) {
    auto* s_current = selectedPartition();
    using Result    = std::invoke_result_t<Fun, Partition&>;
    if constexpr ( std::is_void_v<Result> ) {
      if ( !s_current ) return false;
      s_current->with_lock( std::forward<Fun>( f ) );
      return true;
    } else {
      if ( !s_current ) return std::optional<Result>{};
      return std::optional<Result>{ s_current->with_lock( std::forward<Fun>( f ) ) };
    }
  }

  template <typename Fun>
  StatusCode fwd( Fun&& f ) {
    return with_current_partition( [&]( Partition& p ) -> StatusCode { return f( p ); } )
        .value_or( StatusCode{ IDataProviderSvc::Status::INVALID_ROOT } );
  }

  Gaudi::Property<CLID>        m_rootCLID{ this, "RootCLID", 110 /*CLID_Event*/, "CLID of root entry" };
  Gaudi::Property<std::string> m_rootName{ this, "RootName", "/Event", "name of root entry" };
  Gaudi::Property<bool>        m_forceLeaves{ this, "ForceLeaves", false,
                                       "force creation of default leaves on registerObject" };
  Gaudi::Property<std::string> m_loader{ this, "DataLoader", "EventPersistencySvc" };
  Gaudi::Property<size_t>      m_slots{ this, "EventSlots", 1, "number of event slots" };
  Gaudi::Property<bool>        m_printPoolStats{ this, "PrintPoolStats", false, "Print memory pool statistics" };
  Gaudi::Property<std::size_t> m_poolSize{ this, "PoolSize", 1024, "Initial per-event memory pool size [KiB]" };
  Gaudi::Property<std::size_t> m_estStoreBuckets{ this, "StoreBuckets", 100,
                                                  "Estimated number of buckets in the store" };
  Gaudi::Property<float, LoadFactorVerifier> m_storeMaxLoadFactor{
      this, "StoreMaxLoadFactor", 0.5f,
      "Maximum entries per bucket: 0.5 balances lookup speed and memory; use 0.25 for large lookup-heavy stores, "
      "or 1.0 to reduce bucket memory. Applied at store creation/reset." };
  mutable Gaudi::Accumulators::AveragingCounter<std::size_t> m_usedPoolSize, m_servedPoolAllocations,
      m_usedPoolAllocations, m_storeEntries, m_storeBuckets;
  mutable Gaudi::Accumulators::MaxAccumulator<Gaudi::Accumulators::atomicity::full, std::size_t> m_largestStore;

  // Convert to bytes
  std::size_t poolSize() const { return m_poolSize * 1024; }

  void fillStats( Partition& p ) const {
    // Empty resets (including initial setRoot) are not workload samples.
    if ( !m_printPoolStats || !p.store || !p.store->size() ) return;
    m_storeEntries += p.store->size();
    m_largestStore += p.store->size();
    m_usedPoolSize += p.store->used_bytes();
    m_storeBuckets += p.store->used_buckets();
    m_usedPoolAllocations += p.store->used_blocks();
    m_servedPoolAllocations += p.store->num_allocations();
  }

  void sampleStores() {
    for ( auto& partition : m_partitions ) partition.with_lock( [this]( Partition& p ) { fillStats( p ); } );
  }

  std::string tuningAdvice() const {
    if ( !m_storeEntries.nEntries() ) return {};
    const auto factor = m_storeMaxLoadFactor.value();
    return fmt::format( "Largest sampled store: {} entries. For similar input, try StoreBuckets >= {:.0f} at "
                        "StoreMaxLoadFactor={}; allow headroom for larger events. Compare 0.25 for lookup-heavy jobs, "
                        "0.5 for a speed/memory balance, or 1.0 to reduce bucket memory. "
                        "Measure job time and memory; store size alone does not determine the best load factor.",
                        m_largestStore.max(), std::ceil( static_cast<double>( m_largestStore.max() ) / factor ),
                        factor );
  }

  void initStore( Partition& p ) {
    if ( p.store ) {
      // re-use the existing memory pool
      p.store->reset( m_storeMaxLoadFactor );
    } else {
      p.store.emplace( m_estStoreBuckets, poolSize(), this, m_storeMaxLoadFactor );
    }
  }

  StatusCode resetPartition( Partition& p ) {
    p.onlyThisID.clear();
    fillStats( p );
    initStore( p );
    return StatusCode::SUCCESS;
  }

  const Entry* entryFor( Partition const& p, const IRegistry* registry ) const {
    auto* entry = dynamic_cast<const Entry*>( registry );
    return entry && entry->dataSvc() == this && p.store->find( entry->identifierView() ) == entry ? entry : nullptr;
  }

  const Entry* entryFor( Partition const& p, DataObject const* object ) const {
    if ( !object ) return nullptr;
    auto* entry = entryFor( p, object->registry() );
    return entry && entry->object() == object ? entry : nullptr;
  }

  SmartIF<IConversionSvc> m_dataLoader;

  /// Items to be pre-loaded
  std::vector<DataStoreItem> m_preLoads;

  /// The actual store(s)
  std::vector<SynchronizedPartition> m_partitions;

  // A single source of truth: slots and their count are published together.
  // Capacity is reserved once, so returning a slot does not allocate.
  Gaudi::cxx::SynchronizedValue<std::vector<size_t>> m_freeSlots;

  void initFreeSlots() {
    m_freeSlots.with_lock( [this]( std::vector<size_t>& slots ) {
      slots.clear();
      slots.reserve( m_partitions.size() );
      for ( size_t i = m_partitions.size(); i != 0; --i ) slots.push_back( i - 1 );
    } );
  }

  Gaudi::Property<std::vector<std::string>> m_inhibitPrefixes{
      this,
      "InhibitedPathPrefixes",
      {},
      "Prefixes of TES locations that will not be loaded by the persistency service " };
  Gaudi::Property<bool> m_followLinksToAncestors{
      this, "FollowLinksToAncestors", true,
      "Load objects which reside in files other than the one corresponding to the root of the event store" };

public:
  using extends::extends;

  CLID               rootCLID() const override;
  const std::string& rootName() const override;
  StatusCode         setDataLoader( IConversionSvc* svc, IDataProviderSvc* dpsvc ) override;

  size_t     allocateStore( int evtnumber ) override;
  StatusCode freeStore( size_t partition ) override;
  size_t     freeSlots() override {
    // Snapshot only: callers must use allocateStore() to reserve a slot.
    return m_freeSlots.with_lock( []( const std::vector<size_t>& slots ) { return slots.size(); } );
  }
  StatusCode selectStore( size_t partition ) override;
  StatusCode clearStore() override;
  StatusCode clearStore( size_t partition ) override;
  StatusCode setNumberOfStores( size_t slots ) override;
  size_t     getNumberOfStores() const override { return m_slots; }
  size_t     getPartitionNumber( int eventnumber ) const override;
  bool       exists( const DataObjID& id ) override {
    DataObject* pObject{ nullptr };
    return findObject( id.fullKey(), pObject ).isSuccess();
  }

  StatusCode objectParent( const DataObject*, IRegistry*& ) override { return dummy( __FUNCTION__ ); }
  StatusCode objectParent( const IRegistry*, IRegistry*& ) override { return dummy( __FUNCTION__ ); }
  StatusCode objectLeaves( const DataObject* object, std::vector<IRegistry*>& leaves ) override {
    leaves.clear();
    return fwd( [&]( Partition& p ) {
      return entryFor( p, object ) ? objectLeaves( object->registry(), leaves ) : StatusCode::FAILURE;
    } );
  }
  StatusCode objectLeaves( const IRegistry* registry, std::vector<IRegistry*>& leaves ) override;

  StatusCode clearSubTree( std::string_view ) override;
  StatusCode clearSubTree( DataObject* obj ) override {
    return fwd( [&]( Partition& p ) {
      auto* entry = entryFor( p, obj );
      return entry ? clearSubTree( entry->identifierView() ) : StatusCode::FAILURE;
    } );
  }

  StatusCode traverseSubTree( std::string_view, IDataStoreAgent* ) override;
  StatusCode traverseSubTree( DataObject* obj, IDataStoreAgent* pAgent ) override {
    return fwd( [&]( Partition& p ) {
      auto* entry = entryFor( p, obj );
      return entry ? traverseSubTree( entry->identifierView(), pAgent ) : StatusCode::FAILURE;
    } );
  }
  StatusCode traverseTree( IDataStoreAgent* pAgent ) override { return traverseSubTree( std::string_view{}, pAgent ); }

  StatusCode setRoot( std::string root_name, DataObject* pObject ) override;
  StatusCode setRoot( std::string root_path, IOpaqueAddress* pRootAddr ) override;

  StatusCode unregisterAddress( std::string_view ) override { return dummy( __FUNCTION__ ); };
  StatusCode unregisterAddress( IRegistry*, std::string_view ) override { return dummy( __FUNCTION__ ); };

  StatusCode registerAddress( std::string_view fullPath, IOpaqueAddress* pAddress ) override;
  StatusCode registerAddress( IRegistry* parentObj, std::string_view objectPath, IOpaqueAddress* pAddress ) override;
  StatusCode registerObject( std::string_view parentPath, std::string_view objectPath, DataObject* pObject ) override;
  StatusCode registerObject( DataObject* parentObj, std::string_view objectPath, DataObject* pObject ) override;
  StatusCode registerObject( const EventContext& ctx, std::string_view path, DataObject* pObject ) override;
  StatusCode unregisterObject( std::string_view ) override;
  StatusCode unregisterObject( DataObject* obj ) override {
    return fwd( [&]( Partition& p ) {
      auto* entry = entryFor( p, obj );
      return entry ? unregisterObject( entry->identifierView() ) : StatusCode::FAILURE;
    } );
  }
  StatusCode unregisterObject( DataObject* obj, std::string_view sr ) override {
    if ( !obj ) return unregisterObject( sr );
    return fwd( [&]( Partition& p ) {
      return entryFor( p, obj ) ? unregisterObject( ( obj->registry()->identifier() + '/' ).append( sr ) )
                                : StatusCode::FAILURE;
    } );
  };
  StatusCode retrieveObject( const EventContext& ctx, std::string_view path, DataObject*& pObject ) override;
  StatusCode retrieveObject( IRegistry* pDirectory, std::string_view path, DataObject*& pObject ) override;

  StatusCode findObject( IRegistry* pDirectory, std::string_view path, DataObject*& pObject ) override;
  StatusCode findObject( std::string_view fullPath, DataObject*& pObject ) override;

  StatusCode updateObject( IRegistry* ) override { return dummy( __FUNCTION__ ); }
  StatusCode updateObject( DataObject* ) override { return dummy( __FUNCTION__ ); }

  StatusCode addPreLoadItem( const DataStoreItem& ) override;
  StatusCode removePreLoadItem( const DataStoreItem& ) override;
  StatusCode resetPreLoad() override {
    m_preLoads.clear();
    return StatusCode::SUCCESS;
  }
  StatusCode preLoad() override;

  StatusCode linkObject( IRegistry*, std::string_view, DataObject* ) override { return dummy( __FUNCTION__ ); }
  StatusCode linkObject( std::string_view, DataObject* ) override { return dummy( __FUNCTION__ ); }
  StatusCode unlinkObject( IRegistry*, std::string_view ) override { return dummy( __FUNCTION__ ); }
  StatusCode unlinkObject( DataObject*, std::string_view ) override { return dummy( __FUNCTION__ ); }
  StatusCode unlinkObject( std::string_view ) override { return dummy( __FUNCTION__ ); }

  StatusCode initialize() override {
    if ( auto status = extends::initialize(); status.isFailure() ) return status;
    resetSelection();
    if ( !setNumberOfStores( m_slots ).isSuccess() ) {
      error() << "Cannot set number of slots" << endmsg;
      return StatusCode::FAILURE;
    }
    m_partitions = std::vector<SynchronizedPartition>( m_slots );
    // m_partitions is now full of empty std::optionals, fill them now.
    for ( auto& synced_p : m_partitions ) {
      synced_p.with_lock( [this]( Partition& p ) { initStore( p ); } );
    }
    initFreeSlots();
    selectStore( 0 ).ignore();

    auto loader = serviceLocator()->service( m_loader ).as<IConversionSvc>().get();
    if ( !loader ) {
      error() << "Cannot get IConversionSvc " << m_loader.value() << endmsg;
      return StatusCode::FAILURE;
    }
    return setDataLoader( loader, nullptr );
  }
  StatusCode finalize() override {
    if ( m_printPoolStats ) {
      sampleStores();
      info() << "Mean memory pool usage: " << float( 1e-3f * float( m_usedPoolSize.mean() ) ) << " KiB serving "
             << float( m_servedPoolAllocations.mean() ) << " allocations from " << float( m_usedPoolAllocations.mean() )
             << " to produce " << float( m_storeEntries.mean() ) << " entries in " << float( m_storeBuckets.mean() )
             << " buckets" << endmsg;
      if ( auto advice = tuningAdvice(); !advice.empty() ) info() << advice << endmsg;
    }
    resetSelection();
    setDataLoader( nullptr, nullptr ).ignore(); // release
    return extends::finalize();
  }
};

// Instantiation of a static factory class used by clients to create
// instances of this service
DECLARE_COMPONENT( EvtStoreSvc )

CLID               EvtStoreSvc::rootCLID() const { return m_rootCLID; }
const std::string& EvtStoreSvc::rootName() const { return m_rootName; }
StatusCode         EvtStoreSvc::setDataLoader( IConversionSvc* pDataLoader, IDataProviderSvc* dpsvc ) {
  if ( pDataLoader ) {
    auto status = pDataLoader->setDataProvider( dpsvc ? dpsvc : this );
    if ( status.isFailure() ) return status;
  }
  m_dataLoader = pDataLoader;
  return StatusCode::SUCCESS;
}
/// Allocate a store partition for a given event number
size_t EvtStoreSvc::allocateStore( int evtnumber ) {
  if ( evtnumber < 0 ) return std::string::npos;
  auto slot = m_freeSlots.with_lock( []( std::vector<size_t>& slots ) {
    if ( slots.empty() ) return std::string::npos;
    const auto slot = slots.back();
    slots.pop_back();
    return slot;
  } );
  if ( slot != std::string::npos ) {
    [[maybe_unused]] auto prev = m_partitions[slot].with_lock(
        [evtnumber]( Partition& p ) { return std::exchange( p.eventNumber, evtnumber ); } );
    assert( prev == -1 );
  }
  return slot;
}
/// Set the number of event slots (copies of DataSvc objects).
StatusCode EvtStoreSvc::setNumberOfStores( size_t slots ) {
  if ( slots < size_t{ 1 } ) {
    error() << "Invalid number of slots (" << slots << ")" << endmsg;
    return StatusCode::FAILURE;
  }
  if ( FSMState() == Gaudi::StateMachine::INITIALIZED || FSMState() == Gaudi::StateMachine::RUNNING ) {
    error() << "Too late to change the number of slots!" << endmsg;
    return StatusCode::FAILURE;
  }
  m_slots = slots;
  Gaudi::Concurrency::ConcurrencyManager::setNumConcEvents( slots );
  return StatusCode::SUCCESS;
}
/// Get the partition number corresponding to a given event
size_t EvtStoreSvc::getPartitionNumber( int eventnumber ) const {
  if ( eventnumber < 0 ) return std::string::npos;
  auto i = std::find_if(
      begin( m_partitions ), end( m_partitions ),
      Gaudi::cxx::with_lock( [eventnumber]( const Partition& p ) { return p.eventNumber == eventnumber; } ) );
  return i != end( m_partitions ) ? std::distance( begin( m_partitions ), i ) : std::string::npos;
}
/// Activate a partition object. The  identifies the partition uniquely.
StatusCode EvtStoreSvc::selectStore( size_t partition ) {
  if ( partition >= m_partitions.size() ) return StatusCode::FAILURE;
  m_current.local() = &m_partitions[partition];
  currentPartition  = { m_selectionID, &m_partitions[partition] };
  return StatusCode::SUCCESS;
}
/// Free a store partition
StatusCode EvtStoreSvc::freeStore( size_t partition ) {
  if ( partition >= m_partitions.size() ) return StatusCode::FAILURE;
  auto prev = m_partitions[partition].with_lock( []( Partition& p ) { return std::exchange( p.eventNumber, -1 ); } );
  if ( prev == -1 ) return StatusCode::FAILURE; // double free -- should never happen!
  m_freeSlots.with_lock( [partition]( std::vector<size_t>& slots ) { slots.push_back( partition ); } );
  return StatusCode::SUCCESS;
}
/// Remove all data objects in one 'slot' of the data store.
StatusCode EvtStoreSvc::clearStore( size_t partition ) {
  if ( partition >= m_partitions.size() ) return StatusCode::FAILURE;
  return m_partitions[partition].with_lock( [this]( Partition& p ) { return resetPartition( p ); } );
}
StatusCode EvtStoreSvc::clearSubTree( std::string_view top ) {
  top = normalize_path( top, rootName() );
  return fwd( [&]( Partition& p ) {
    const bool root = top.empty();
    if ( !p.store->erase( top ) ) return StatusCode::FAILURE;
    if ( root ) p.onlyThisID.clear();
    return StatusCode::SUCCESS;
  } );
}

StatusCode EvtStoreSvc::clearStore() {
  return fwd( [this]( Partition& p ) { return resetPartition( p ); } );
}
StatusCode EvtStoreSvc::objectLeaves( const IRegistry* registry, std::vector<IRegistry*>& leaves ) {
  leaves.clear();
  if ( !registry ) return StatusCode::FAILURE;
  return fwd( [&]( Partition& p ) {
    auto* entry = entryFor( p, registry );
    if ( !entry ) return StatusCode::FAILURE;
    const auto path = entry->identifierView();
    for ( const auto& [key, entry] : *p.store ) {
      if ( key != path && inSubTree( key, path ) &&
           std::string_view{ key }.substr( path.empty() ? 0 : path.size() + 1 ).find( '/' ) == std::string_view::npos )
        leaves.push_back( const_cast<Entry*>( &entry ) );
    }
    return StatusCode::SUCCESS;
  } );
}
StatusCode EvtStoreSvc::traverseSubTree( std::string_view top, IDataStoreAgent* pAgent ) {
  if ( !pAgent ) return StatusCode::FAILURE;
  return fwd( [&]( Partition& p ) {
    top                              = normalize_path( top, rootName() );
    unsigned int nbSlashesInRootName = std::count( rootName().begin(), rootName().end(), '/' );
    auto cmp = []( const Entry* lhs, const Entry* rhs ) { return lhs->identifierView() < rhs->identifierView(); };
    std::set<const Entry*, decltype( cmp )> keys{ std::move( cmp ) };
    for ( const auto& v : *p.store ) {
      if ( inSubTree( v.first, top ) ) keys.insert( &v.second );
    }
    auto k = keys.begin();
    while ( k != keys.end() ) {
      const auto id     = ( *k )->identifierView();
      int        level  = std::count( id.begin(), id.end(), '/' ) + nbSlashesInRootName;
      bool       accept = pAgent->analyse( const_cast<Entry*>( *( k++ ) ), level );
      if ( !accept ) {
        k = std::find_if_not( k, keys.end(), [&id]( const auto& e ) { return inSubTree( e->identifierView(), id ); } );
      }
    }
    return StatusCode::SUCCESS;
  } );
}
StatusCode EvtStoreSvc::setRoot( std::string root_path, DataObject* pObject ) {
  if ( !pObject ) return Status::INVALID_OBJECT;
  if ( pObject->registry() ) return Status::OBJ_NOT_LOADED;
  if ( msgLevel( MSG::DEBUG ) ) {
    debug() << "setRoot( " << root_path << ", (DataObject*)" << (void*)pObject << " )" << endmsg;
  }
  return clearStore().andThen( [&] { return registerObject( nullptr, root_path, pObject ); } );
}
StatusCode EvtStoreSvc::setRoot( std::string root_path, IOpaqueAddress* pRootAddr ) {
  auto rootAddr = std::unique_ptr<IOpaqueAddress>( pRootAddr );
  if ( msgLevel( MSG::DEBUG ) ) {
    debug() << "setRoot( " << root_path << ", (IOpaqueAddress*)" << rootAddr.get();
    if ( rootAddr ) debug() << "[ " << rootAddr->par()[0] << ", " << rootAddr->par()[1] << " ]";
    debug() << " )" << endmsg;
  }
  if ( auto status = clearStore(); status.isFailure() ) return status;
  if ( !m_dataLoader ) return Status::NO_DATA_LOADER;
  if ( !rootAddr ) return Status::INVALID_OBJ_ADDR; // Precondition: Address must be valid
  if ( !m_followLinksToAncestors &&
       !with_current_partition( [&]( Partition& p ) { p.onlyThisID = rootAddr->par()[0]; } ) ) {
    return Status::INVALID_ROOT;
  }
  auto dummy  = Entry{ root_path, this };
  auto object = createObj( *m_dataLoader, *rootAddr ); // Call data loader
  if ( !object ) {
    with_current_partition( []( Partition& p ) { p.onlyThisID.clear(); } );
    return Status::INVALID_OBJECT;
  }
  if ( msgLevel( MSG::DEBUG ) ) { debug() << "Root Object " << root_path << " created " << endmsg; }
  object->setRegistry( &dummy );
  rootAddr->setRegistry( &dummy );
  auto status = m_dataLoader->fillObjRefs( rootAddr.get(), object.get() );
  if ( status.isSuccess() ) {
    auto pObject = object.get();
    object->setRegistry( nullptr );
    status = registerObject( nullptr, root_path, pObject );
    if ( status.isSuccess() ) {
      object.release();
      pObject->registry()->setAddress( rootAddr.release() );
    }
  }
  if ( status.isFailure() ) with_current_partition( []( Partition& p ) { p.onlyThisID.clear(); } );
  return status;
}
StatusCode EvtStoreSvc::registerAddress( std::string_view path, IOpaqueAddress* pAddr ) {
  return registerAddress( nullptr, path, pAddr );
}
StatusCode EvtStoreSvc::registerAddress( IRegistry* pReg, std::string_view path, IOpaqueAddress* pAddr ) {
  auto addr = std::unique_ptr<IOpaqueAddress>( pAddr );
  if ( !m_dataLoader ) return Status::NO_DATA_LOADER;
  if ( !addr ) return Status::INVALID_OBJ_ADDR; // Precondition: Address must be valid
  if ( msgLevel( MSG::DEBUG ) ) {
    debug() << "registerAddress( (IRegistry*)" << (void*)pReg << ", " << path << ", (IOpaqueAddress*)" << addr.get()
            << "[ " << addr->par()[0] << ", " << addr->par()[1] << " ]"
            << " )" << endmsg;
  }
  if ( path.empty() || path[0] != '/' ) return StatusCode::FAILURE;
  const auto from_other_file = with_current_partition(
      [&]( const Partition& p ) { return !p.onlyThisID.empty() && addr->par()[0] != p.onlyThisID; } );
  if ( !from_other_file ) return Status::INVALID_ROOT;
  if ( *from_other_file ) {
    if ( msgLevel( MSG::DEBUG ) )
      debug() << "Attempt to load " << addr->par()[1] << " from file " << addr->par()[0] << " blocked -- different file"
              << endmsg;
    return StatusCode::SUCCESS;
  }
  if ( std::any_of(
           m_inhibitPrefixes.begin(), m_inhibitPrefixes.end(),
           [addrPath = addr->par()[1]]( std::string_view prefix ) { return addrPath.starts_with( prefix ); } ) ) {
    if ( msgLevel( MSG::DEBUG ) )
      debug() << "Attempt to load " << addr->par()[1] << " from file " << addr->par()[0] << " blocked -- path inhibited"
              << endmsg;
    return StatusCode::SUCCESS;
  }

  auto fullpath = ( pReg ? pReg->identifier() : m_rootName.value() ) + std::string{ path };
  // the data loader expects the path _including_ the root
  auto dummy  = Entry{ fullpath, this };
  auto object = createObj( *m_dataLoader, *addr ); // Call data loader
  if ( !object ) return Status::INVALID_OBJECT;
  object->setRegistry( &dummy );
  addr->setRegistry( &dummy );
  auto status = m_dataLoader->fillObjRefs( addr.get(), object.get() );
  if ( !status.isSuccess() ) return status;
  // note: put will overwrite the registry in pObject to point at the
  //       one actually used -- so we do not dangle, pointing at dummy beyond its
  //       lifetime
  if ( msgLevel( MSG::DEBUG ) ) {
    auto ptr = object.get();
    debug() << "registerAddress: " << std::quoted( normalize_path( fullpath, rootName() ) ) << " (DataObject*)"
            << static_cast<void*>( ptr ) << ( ptr ? " -> " + System::typeinfoName( typeid( *ptr ) ) : std::string{} )
            << endmsg;
  }
  return fwd( [&]( Partition& p ) -> StatusCode {
    auto key               = normalize_path( fullpath, rootName() );
    auto [entry, inserted] = p.store->put( key, object.get(), addr.get() );
    if ( !inserted ) {
      if ( entry->object() ) return StatusCode{ Status::DOUBL_OBJ_PATH };
      entry->fillDirectory( std::move( object ) ); // Fill a ForceLeaves directory.
      entry->setAddress( addr.release() );
    } else {
      object.release();
      addr.release();
    }
    return StatusCode::SUCCESS;
  } );
}
StatusCode EvtStoreSvc::registerObject( std::string_view parentPath, std::string_view objectPath,
                                        DataObject* pObject ) {
  return parentPath.empty()
             ? registerObject( nullptr, objectPath, pObject )
             : registerObject( nullptr, std::string{ parentPath }.append( "/" ).append( objectPath ), pObject );
}
StatusCode EvtStoreSvc::registerObject( DataObject* parentObj, std::string_view path, DataObject* pObject ) {
  if ( parentObj ) return StatusCode::FAILURE;
  if ( !pObject ) return Status::INVALID_OBJECT;
  path = normalize_path( path, rootName() );
  return fwd( [&]( Partition& p ) -> StatusCode {
    if ( pObject->registry() ) return StatusCode{ Status::OBJ_NOT_LOADED };
    if ( m_forceLeaves ) {
      auto dir = path;
      for ( auto i = dir.rfind( '/' ); i != std::string_view::npos; i = dir.rfind( '/' ) ) {
        dir = dir.substr( 0, i );
        if ( !p.store->find( dir ) ) {
          if ( msgLevel( MSG::DEBUG ) ) {
            debug() << "registerObject: adding directory " << std::quoted( dir ) << endmsg;
          }
          p.store->put( dir, nullptr );
        }
      }
    }
    if ( msgLevel( MSG::DEBUG ) ) {
      auto ptr = pObject;
      debug() << "registerObject: " << std::quoted( path ) << " (DataObject*)" << static_cast<void*>( ptr )
              << ( ptr ? " -> " + System::typeinfoName( typeid( *ptr ) ) : std::string{} ) << endmsg;
    }
    auto [entry, inserted] = p.store->put( path, pObject );
    if ( !inserted ) {
      if ( entry->object() ) return StatusCode{ Status::DOUBL_OBJ_PATH };
      entry->fillDirectory( std::unique_ptr<DataObject>{ pObject } ); // Fill a ForceLeaves directory.
    }
    return StatusCode::SUCCESS;
  } );
}
StatusCode EvtStoreSvc::registerObject( const EventContext& ctx, std::string_view path, DataObject* pObject ) {
  if ( auto sc = selectStore( ctx.slot() ); !sc ) return sc;
  return registerObject( nullptr, path, pObject );
}
StatusCode EvtStoreSvc::retrieveObject( const EventContext& ctx, std::string_view path, DataObject*& pObject ) {
  if ( auto sc = selectStore( ctx.slot() ); !sc ) return sc;
  return retrieveObject( static_cast<IRegistry*>( nullptr ), path, pObject );
}
StatusCode EvtStoreSvc::retrieveObject( IRegistry* pDirectory, std::string_view path, DataObject*& pObject ) {
  pObject = nullptr;
  if ( pDirectory ) return StatusCode::FAILURE;
  return fwd( [&]( Partition& p ) {
    path    = normalize_path( path, rootName() );
    pObject = p.store->get( path );
    if ( msgLevel( MSG::DEBUG ) ) {
      debug() << "retrieveObject: " << std::quoted( path ) << " (DataObject*)" << (void*)pObject
              << ( pObject ? " -> " + System::typeinfoName( typeid( *pObject ) ) : std::string{} ) << endmsg;
    }
    return pObject ? StatusCode::SUCCESS : StatusCode::FAILURE;
  } );
}
StatusCode EvtStoreSvc::findObject( IRegistry* pDirectory, std::string_view path, DataObject*& pObject ) {
  return retrieveObject( pDirectory, path, pObject );
}
StatusCode EvtStoreSvc::findObject( std::string_view fullPath, DataObject*& pObject ) {
  return retrieveObject( nullptr, fullPath, pObject );
}
StatusCode EvtStoreSvc::unregisterObject( std::string_view sr ) {
  sr = normalize_path( sr, rootName() );
  return fwd( [&]( Partition& p ) {
    const bool root = sr.empty();
    if ( !p.store->unregisterObject( sr ) ) return StatusCode::FAILURE;
    if ( root ) p.onlyThisID.clear();
    return StatusCode::SUCCESS;
  } );
}
StatusCode EvtStoreSvc::addPreLoadItem( const DataStoreItem& item ) {
  auto i = std::find( m_preLoads.begin(), m_preLoads.end(), item );
  if ( i == m_preLoads.end() ) m_preLoads.push_back( item );
  return StatusCode::SUCCESS;
}
StatusCode EvtStoreSvc::removePreLoadItem( const DataStoreItem& item ) {
  std::erase( m_preLoads, item );
  return StatusCode::SUCCESS;
}
StatusCode EvtStoreSvc::preLoad() {
  for ( const auto& i : m_preLoads ) {
    DataObject* pObj;
    if ( msgLevel( MSG::DEBUG ) ) debug() << "Preloading " << i.path() << endmsg;
    retrieveObject( nullptr, i.path(), pObj ).ignore();
  }
  return StatusCode::SUCCESS;
}

#if defined( BUILD_UNIT_TESTS )
#  include <GaudiKernel/ConversionSvc.h>
#  include <GaudiKernel/GenericAddress.h>
#  include <barrier>
#  include <catch2/catch_test_macros.hpp>
#  include <catch2/generators/catch_generators.hpp>
#  include <limits>
#  include <thread>

namespace {
  struct TestSvcLocator : implements<ISvcLocator> {
    const std::list<IService*>& getServices() const override {
      static const std::list<IService*> services;
      return services;
    }
    bool               existsService( std::string_view ) const override { return false; }
    SmartIF<IService>& service( const Gaudi::Utils::TypeNameString&, bool ) override {
      static SmartIF<IService> missing;
      return missing;
    }
  };

  struct TrackedObject : DataObject {
    unsigned& destructions;
    explicit TrackedObject( unsigned& count ) : destructions{ count } {}
    ~TrackedObject() override { ++destructions; }
  };
} // namespace

struct TestStore {
  SmartIF<ISvcLocator> locator{ new TestSvcLocator };
  EvtStoreSvc          service{ "TestEvtStoreSvc", locator };
  TestStore() {
    service.m_partitions = std::vector<SynchronizedPartition>( 2 );
    for ( auto& partition : service.m_partitions )
      partition.with_lock( [&]( Partition& p ) { service.initStore( p ); } );
    service.m_slots = 2;
    service.initFreeSlots();
    service.selectStore( 0 ).ignore();
  }
  auto& preloads() { return service.m_preLoads; }
  void  deselect() { service.resetSelection(); }
  auto  bucketCount() {
    return service.with_current_partition( []( Partition& p ) { return p.store->used_buckets(); } ).value();
  }
  float loadFactor() const { return service.m_storeMaxLoadFactor; }
  float activeLoadFactor() {
    return service.with_current_partition( []( Partition& p ) { return p.store->max_load_factor(); } ).value();
  }
  void        loadFactor( float value ) { service.m_storeMaxLoadFactor = value; }
  std::string advice() const { return service.tuningAdvice(); }
  void        sampleStores() { service.sampleStores(); }
};

TEST_CASE( "EvtStoreSvc unregister transfers ownership and removes descendants" ) {
  const auto        mode          = GENERATE( 0, 1, 2 );
  unsigned          targetDeleted = 0, childDeleted = 0, siblingDeleted = 0;
  TestStore         store;
  IDataProviderSvc& data   = store.service;
  auto*             parent = new DataObject;
  auto*             target = new TrackedObject{ targetDeleted };
  REQUIRE( data.registerObject( "/Event/Parent", parent ).isSuccess() );
  REQUIRE( data.registerObject( "/Event/Parent/Target", target ).isSuccess() );
  REQUIRE( data.registerObject( "/Event/Parent/Target/Child", new TrackedObject{ childDeleted } ).isSuccess() );
  REQUIRE( data.registerObject( "/Event/Parent/TargetSibling", new TrackedObject{ siblingDeleted } ).isSuccess() );

  const auto status = mode == 0   ? data.unregisterObject( target->registry()->identifier() )
                      : mode == 1 ? data.unregisterObject( target )
                                  : data.unregisterObject( parent, "Target" );
  REQUIRE( status.isSuccess() );
  REQUIRE( targetDeleted == 0 );
  std::unique_ptr<DataObject> reclaimed{ target };
  CHECK( target->registry() == nullptr );
  CHECK( childDeleted == 1 );
  CHECK( siblingDeleted == 0 );
  DataObject* found = nullptr;
  CHECK( data.findObject( "/Event/Parent/Target", found ).isFailure() );
  CHECK( data.findObject( "/Event/Parent/Target/Child", found ).isFailure() );
  CHECK( data.findObject( "/Event/Parent/TargetSibling", found ).isSuccess() );
  CHECK( data.unregisterObject( "/Event/Missing" ).isFailure() );
  CHECK( store.service.clearStore().isSuccess() );
  CHECK( siblingDeleted == 1 );
  CHECK( targetDeleted == 0 );
  reclaimed.reset();
  CHECK( targetDeleted == 1 );
}

TEST_CASE( "EvtStoreSvc unregister root releases the root and deletes its children" ) {
  unsigned          rootDeleted = 0, childDeleted = 0;
  TestStore         store;
  IDataProviderSvc& data = store.service;
  auto*             root = new TrackedObject{ rootDeleted };
  REQUIRE( data.registerObject( "/Event", root ).isSuccess() );
  REQUIRE( data.registerObject( "/Event/Child", new TrackedObject{ childDeleted } ).isSuccess() );
  REQUIRE( data.unregisterObject( root ).isSuccess() );
  REQUIRE( rootDeleted == 0 );
  std::unique_ptr<DataObject> reclaimed{ root };
  CHECK( root->registry() == nullptr );
  CHECK( childDeleted == 1 );
  DataObject* found = nullptr;
  CHECK( data.findObject( "/Event/Child", found ).isFailure() );
  CHECK( store.service.clearStore().isSuccess() );
  CHECK( rootDeleted == 0 );
}

TEST_CASE( "EvtStoreSvc subtree operations respect path components" ) {
  TestStore         store;
  IDataProviderSvc& data    = store.service;
  auto*             root    = new DataObject;
  auto*             child   = new DataObject;
  auto*             sibling = new DataObject;
  REQUIRE( data.registerObject( "/Event", root ).isSuccess() );
  REQUIRE( data.registerObject( "/Event/Foo", child ).isSuccess() );
  REQUIRE( data.registerObject( "/Event/Foo/Child", new DataObject ).isSuccess() );
  REQUIRE( data.registerObject( "/Event/FooBar", sibling ).isSuccess() );
  std::vector<IRegistry*> leaves;
  REQUIRE( store.service.objectLeaves( root, leaves ).isSuccess() );
  CHECK( leaves.size() == 2 );
  std::vector<std::string> visited;
  auto                     agent = makeDataStoreAgent( [&]( IRegistry* entry, int ) {
    visited.push_back( entry->identifier() );
    return false;
  } );
  REQUIRE( store.service.traverseSubTree( "/Event/Foo", &agent ).isSuccess() );
  CHECK( visited == std::vector<std::string>{ "Foo" } );
  visited.clear();
  auto selective = makeDataStoreAgent( [&]( IRegistry* entry, int ) {
    visited.push_back( entry->identifier() );
    return entry->identifier() != "Foo";
  } );
  REQUIRE( store.service.traverseTree( &selective ).isSuccess() );
  CHECK( std::find( visited.begin(), visited.end(), "FooBar" ) != visited.end() );
  CHECK( std::find( visited.begin(), visited.end(), "Foo/Child" ) == visited.end() );
  CHECK( store.service.traverseTree( nullptr ).isFailure() );
  REQUIRE( store.service.clearSubTree( child ).isSuccess() );
  DataObject* found = nullptr;
  CHECK( data.findObject( "/Event/Foo", found ).isFailure() );
  CHECK( data.findObject( "/Event/Foo/Child", found ).isFailure() );
  CHECK( data.findObject( "/Event/FooBar", found ).isSuccess() );
  CHECK( found == sibling );
  CHECK( data.findObject( "/Eventual/FooBar", found ).isFailure() );
}

TEST_CASE( "EvtStoreSvc isolates service instances and slots" ) {
  TestStore         first;
  TestStore         second;
  IDataProviderSvc& a   = first.service;
  IDataProviderSvc& b   = second.service;
  auto*             one = new DataObject;
  auto*             two = new DataObject;
  REQUIRE( a.registerObject( "/Event/Same", one ).isSuccess() );
  REQUIRE( b.registerObject( "/Event/Same", two ).isSuccess() );
  CHECK( one->registry()->dataSvc() == &a );
  CHECK( two->registry()->dataSvc() == &b );
  DataObject* found = nullptr;
  REQUIRE( a.findObject( "/Event/Same", found ).isSuccess() );
  CHECK( found == one );
  REQUIRE( b.findObject( "/Event/Same", found ).isSuccess() );
  CHECK( found == two );
  CHECK( b.unregisterObject( one ).isFailure() );
  REQUIRE( b.findObject( "/Event/Same", found ).isSuccess() );
  CHECK( found == two );
  REQUIRE( first.service.selectStore( 1 ).isSuccess() );
  auto* other = new DataObject;
  REQUIRE( a.registerObject( "/Event/Same", other ).isSuccess() );
  CHECK( a.unregisterObject( one ).isFailure() );
  REQUIRE( a.findObject( "/Event/Same", found ).isSuccess() );
  CHECK( found == other );
  CHECK( first.service.selectStore( std::string::npos ).isFailure() );
  CHECK( first.service.clearStore( std::string::npos ).isFailure() );
  CHECK( first.service.freeStore( std::string::npos ).isFailure() );
}

TEST_CASE( "EvtStoreSvc failed registration preserves caller ownership" ) {
  unsigned          deleted = 0;
  TestStore         store;
  IDataProviderSvc& data     = store.service;
  auto              existing = std::make_unique<TrackedObject>( deleted );
  auto*             stored   = existing.get();
  REQUIRE( data.registerObject( "/Event/Existing", existing.get() ).isSuccess() );
  existing.release();
  CHECK( data.registerObject( "/Event/Again", stored ).isFailure() );
  auto duplicate = std::make_unique<TrackedObject>( deleted );
  CHECK( data.registerObject( "/Event/Existing", duplicate.get() ).isFailure() );
  DataObject* found = nullptr;
  REQUIRE( data.findObject( "/Event/Existing", found ).isSuccess() );
  CHECK( found == stored );
  CHECK( deleted == 0 );
  REQUIRE( store.service.setProperty( "ForceLeaves", "true" ).isSuccess() );
  REQUIRE( data.registerObject( "/Event/Directory/Child", new DataObject ).isSuccess() );
  REQUIRE( data.registerObject( "/Event/Directory", new DataObject ).isSuccess() );
  TestStore unselected;
  unselected.deselect();
  CHECK( static_cast<IDataProviderSvc&>( unselected.service )
             .registerObject( "/Event/Unselected", duplicate.get() )
             .isFailure() );
  CHECK( deleted == 0 );
}

TEST_CASE( "EvtStoreSvc removes only the requested preload" ) {
  TestStore           store;
  const DataStoreItem first{ "/Event/First" }, second{ "/Event/Second" }, missing{ "/Event/Missing" };
  REQUIRE( store.service.addPreLoadItem( first ).isSuccess() );
  REQUIRE( store.service.addPreLoadItem( second ).isSuccess() );
  REQUIRE( store.service.removePreLoadItem( missing ).isSuccess() );
  CHECK( store.preloads().size() == 2 );
  REQUIRE( store.service.removePreLoadItem( first ).isSuccess() );
  REQUIRE( store.preloads().size() == 1 );
  CHECK( store.preloads().front() == second );
}

TEST_CASE( "EvtStoreSvc replacing the root clears existing objects" ) {
  unsigned          deleted = 0;
  TestStore         store;
  IDataProviderSvc& data = store.service;
  auto*             old  = new TrackedObject{ deleted };
  REQUIRE( data.registerObject( "/Event/Old", old ).isSuccess() );
  CHECK( store.service.setRoot( "/Event", old ).isFailure() );
  CHECK( deleted == 0 );
  auto root = std::make_unique<DataObject>();
  REQUIRE( store.service.setRoot( "/Event", root.get() ).isSuccess() );
  root.release();
  CHECK( deleted == 1 );
}

namespace {
  struct TestConversionSvc : ConversionSvc {
    using ConversionSvc::ConversionSvc;
    bool       failSetup = false, failCreate = false, failFill = false;
    unsigned   creations = 0;
    StatusCode setDataProvider( IDataProviderSvc* ) override {
      return failSetup ? StatusCode::FAILURE : StatusCode::SUCCESS;
    }
    StatusCode createObj( IOpaqueAddress*, DataObject*& object ) override {
      ++creations;
      object = failCreate ? nullptr : new DataObject;
      return failCreate ? StatusCode::FAILURE : StatusCode::SUCCESS;
    }
    StatusCode fillObjRefs( IOpaqueAddress*, DataObject* ) override {
      return failFill ? StatusCode::FAILURE : StatusCode::SUCCESS;
    }
  };
} // namespace

TEST_CASE( "EvtStoreSvc propagates loader setup failures" ) {
  TestStore                  store;
  SmartIF<TestConversionSvc> loader{ new TestConversionSvc{ "TestConversionSvc", store.locator, 1 } };
  loader->failSetup = true;
  CHECK( store.service.setDataLoader( loader, nullptr ).isFailure() );
}

TEST_CASE( "EvtStoreSvc root file filtering owns its filename" ) {
  TestStore                  store;
  SmartIF<TestConversionSvc> loader{ new TestConversionSvc{ "TestConversionSvc", store.locator, 1 } };
  REQUIRE( store.service.setDataLoader( loader, nullptr ).isSuccess() );
  REQUIRE( store.service.setProperty( "FollowLinksToAncestors", "false" ).isSuccess() );
  const std::string filename( 256, 'x' );
  const auto        mode = GENERATE( 0, 1, 2 );
  loader->failCreate     = mode == 0;
  loader->failFill       = mode == 1;
  auto status            = store.service.setRoot( "/Event", new GenericAddress{ 1, 110, filename, "/Event" } );
  CHECK( status.isSuccess() == ( mode == 2 ) );
  if ( mode == 2 ) {
    DataObject* root = nullptr;
    REQUIRE( static_cast<IDataProviderSvc&>( store.service ).findObject( "/Event", root ).isSuccess() );
    REQUIRE( store.service.unregisterObject( root ).isSuccess() );
    delete root;
  }
  loader->failCreate = loader->failFill = false;
  const auto before                     = loader->creations;
  REQUIRE(
      store.service.registerAddress( "/Child", new GenericAddress{ 1, 110, std::string( 256, 'y' ), "/Event/Child" } )
          .isSuccess() );
  CHECK( loader->creations == before + 1 );
}

TEST_CASE( "EvtStoreSvc slot counts support concurrent allocation" ) {
  TestStore store;
  CHECK( store.service.freeSlots() == 2 );
  std::atomic<unsigned> failures{ 0 };
  auto                  exercise = [&] {
    for ( int i = 0; i < 1000; ++i ) {
      auto slot = store.service.allocateStore( i );
      if ( slot == std::string::npos ) {
        ++failures;
        continue;
      }
      if ( store.service.freeSlots() > 2 ) ++failures;
      if ( store.service.freeStore( slot ).isFailure() ) ++failures;
    }
  };
  { std::jthread first{ exercise }, second{ exercise }; }
  CHECK( failures == 0 );
  CHECK( store.service.freeSlots() == 2 );
}

TEST_CASE( "EvtStoreSvc selection remains thread local" ) {
  TestStore         store;
  IDataProviderSvc& data     = store.service;
  auto*             original = new DataObject;
  REQUIRE( data.registerObject( "/Event/Value", original ).isSuccess() );
  bool isolated = false;
  {
    std::jthread thread{ [&] {
      DataObject* found      = original;
      const bool  unselected = data.findObject( "/Event/Value", found ).isFailure() && !found;
      if ( store.service.selectStore( 1 ).isFailure() ) return;
      auto object = std::make_unique<DataObject>();
      if ( data.registerObject( "/Event/Value", object.get() ).isFailure() ) return;
      auto* expected = object.release();
      isolated       = unselected && data.findObject( "/Event/Value", found ).isSuccess() && found == expected;
    } };
  }
  CHECK( isolated );
  DataObject* found = nullptr;
  REQUIRE( data.findObject( "/Event/Value", found ).isSuccess() );
  CHECK( found == original );
}

TEST_CASE( "EvtStoreSvc EventContext access overrides a warm selection cache" ) {
  // TestStore selects slot 0, which warms this thread's currentPartition cache for this service.
  // The EventContext overloads must still reach the slot named by the context, not the cached one.
  TestStore          store;
  IDataProviderSvc&  data = store.service;
  const EventContext slot0{ 0, 0 }, slot1{ 1, 1 };
  auto*              inSlot0 = new DataObject;
  auto*              inSlot1 = new DataObject;
  REQUIRE( data.registerObject( "/Event/Value", inSlot0 ).isSuccess() );
  REQUIRE( data.registerObject( slot1, "/Event/Value", inSlot1 ).isSuccess() );

  DataObject* found = nullptr;
  REQUIRE( data.retrieveObject( slot1, "/Event/Value", found ).isSuccess() );
  CHECK( found == inSlot1 );

  // Warm the cache for slot 1, then read slot 0 through its context.
  REQUIRE( store.service.selectStore( 1 ).isSuccess() );
  REQUIRE( data.retrieveObject( slot0, "/Event/Value", found ).isSuccess() );
  CHECK( found == inSlot0 );

  // Each slot holds only its own object.
  REQUIRE( store.service.selectStore( 0 ).isSuccess() );
  REQUIRE( data.findObject( "/Event/Value", found ).isSuccess() );
  CHECK( found == inSlot0 );
  REQUIRE( store.service.selectStore( 1 ).isSuccess() );
  REQUIRE( data.findObject( "/Event/Value", found ).isSuccess() );
  CHECK( found == inSlot1 );

  // A context naming a slot that does not exist is rejected, and the caller keeps ownership.
  const EventContext missing{ 2, 2 };
  auto               orphan = std::make_unique<DataObject>();
  CHECK( data.registerObject( missing, "/Event/Other", orphan.get() ).isFailure() );
  CHECK( orphan->registry() == nullptr );
  CHECK( data.retrieveObject( missing, "/Event/Value", found ).isFailure() );
}

TEST_CASE( "EvtStoreSvc owns inserted paths across caller mutation and rehash" ) {
  TestStore         store;
  IDataProviderSvc& data   = store.service;
  std::string       path   = "/Event/A/LongPathThatCannotUseSmallStringStorage";
  auto*             object = new DataObject;
  REQUIRE( data.registerObject( path, object ).isSuccess() );
  path.assign( 256, 'x' );
  for ( unsigned i = 0; i < 500; ++i )
    REQUIRE( data.registerObject( "/Event/Other/" + std::to_string( i ), new DataObject ).isSuccess() );
  DataObject* found = nullptr;
  REQUIRE( data.findObject( "/Event/A/LongPathThatCannotUseSmallStringStorage", found ).isSuccess() );
  CHECK( found == object );
}

static_assert( std::is_same_v<decltype( std::declval<const Store&>().get( std::string_view{} ) ), const DataObject*> );
static_assert( std::is_same_v<decltype( std::declval<Store&>().get( std::string_view{} ) ), DataObject*> );

TEST_CASE( "EvtStoreSvc applies the configured load factor at creation and reset" ) {
  TestStore store;
  CHECK( store.loadFactor() == 0.5f );
  CHECK( store.activeLoadFactor() == 0.5f );
  CHECK( store.bucketCount() >= 100 );
  IDataProviderSvc& data   = store.service;
  auto*             object = new DataObject;
  REQUIRE( data.registerObject( "/Event/Existing", object ).isSuccess() );
  REQUIRE( store.service.setProperty( "StoreMaxLoadFactor", "0.25" ).isSuccess() );
  CHECK( store.activeLoadFactor() == 0.5f );
  DataObject* found = nullptr;
  REQUIRE( data.findObject( "/Event/Existing", found ).isSuccess() );
  CHECK( found == object );
  REQUIRE( store.service.clearStore().isSuccess() );
  CHECK( store.activeLoadFactor() == 0.25f );
  for ( unsigned i = 0; i < 1000; ++i )
    REQUIRE( data.registerObject( "/Event/Value/" + std::to_string( i ), new DataObject ).isSuccess() );
  CHECK( store.bucketCount() >= 4000 );
  REQUIRE( store.service.setProperty( "StoreMaxLoadFactor", "1.0" ).isSuccess() );
  REQUIRE( store.service.clearStore( 0 ).isSuccess() );
  CHECK( store.activeLoadFactor() == 1.0f );
}

TEST_CASE( "EvtStoreSvc rejects invalid load factors without changing the property" ) {
  TestStore  store;
  const auto invalid =
      GENERATE( 0.f, -1.f, std::numeric_limits<float>::infinity(), std::numeric_limits<float>::quiet_NaN() );
  CHECK_THROWS_AS( store.loadFactor( invalid ), std::invalid_argument );
  CHECK( store.loadFactor() == 0.5f );
}

TEST_CASE( "EvtStoreSvc slot snapshots do not reserve slots" ) {
  TestStore  store;
  const auto occupied = store.service.allocateStore( 1 );
  REQUIRE( occupied != std::string::npos );
  REQUIRE( store.service.freeSlots() == 1 );
  std::array<size_t, 2> snapshots{}, allocations{};
  std::barrier          ready{ 2 };
  auto                  allocate = [&]( unsigned i ) {
    snapshots[i] = store.service.freeSlots();
    ready.arrive_and_wait();
    allocations[i] = store.service.allocateStore( i + 2 );
  };
  { std::jthread first{ allocate, 0 }, second{ allocate, 1 }; }
  CHECK( snapshots[0] == 1 );
  CHECK( snapshots[1] == 1 );
  CHECK( ( allocations[0] == std::string::npos ) != ( allocations[1] == std::string::npos ) );
  CHECK( store.service.freeSlots() == 0 );
  CHECK( store.service.allocateStore( 4 ) == std::string::npos );
  REQUIRE( store.service.freeStore( occupied ).isSuccess() );
  CHECK( store.service.freeSlots() == 1 );
  CHECK( store.service.freeStore( occupied ).isFailure() );
  CHECK( store.service.freeSlots() == 1 );
  REQUIRE(
      store.service.freeStore( allocations[0] == std::string::npos ? allocations[1] : allocations[0] ).isSuccess() );
  CHECK( store.service.freeSlots() == 2 );
}

TEST_CASE( "EvtStoreSvc tuning advice uses the largest populated sample" ) {
  TestStore store;
  REQUIRE( store.service.setProperty( "PrintPoolStats", "true" ).isSuccess() );
  CHECK( store.advice().empty() );
  REQUIRE( store.service.clearStore().isSuccess() );
  CHECK( store.advice().empty() );
  IDataProviderSvc& data = store.service;
  for ( unsigned i = 0; i < 20; ++i )
    REQUIRE( data.registerObject( "/Event/Value/" + std::to_string( i ), new DataObject ).isSuccess() );
  REQUIRE( store.service.clearStore().isSuccess() );
  for ( unsigned i = 0; i < 31; ++i )
    REQUIRE( data.registerObject( "/Event/Value/" + std::to_string( i ), new DataObject ).isSuccess() );
  // Finalization also samples stores that have not been cleared yet.
  store.sampleStores();
  auto advice = store.advice();
  CHECK( advice.find( "Largest sampled store: 31 entries" ) != std::string::npos );
  CHECK( advice.find( "StoreBuckets >= 62" ) != std::string::npos );
  store.loadFactor( 0.25f );
  CHECK( store.advice().find( "StoreBuckets >= 124" ) != std::string::npos );
}

TEST_CASE( "EvtStoreSvc tuning statistics remain optional" ) {
  TestStore         store;
  IDataProviderSvc& data = store.service;
  REQUIRE( data.registerObject( "/Event/Value", new DataObject ).isSuccess() );
  store.sampleStores();
  CHECK( store.advice().empty() );
}

TEST_CASE( "EvtStoreSvc arena keys preserve the full view and survive reset" ) {
  const std::array  paths{ std::string{ "/Event" }, std::string{ "/Event/A" },
                          std::string{ "/Event/APathLongerThanSmallStringStorage" },
                          std::string{ "/Event/A\0Suffix", sizeof( "/Event/A\0Suffix" ) - 1 } };
  const auto        expected = paths[GENERATE( 0, 1, 2, 3 )];
  auto              path     = expected;
  TestStore         store;
  IDataProviderSvc& data   = store.service;
  auto*             object = new DataObject;
  REQUIRE( data.registerObject( path, object ).isSuccess() );
  path.assign( 1024, 'x' );
  DataObject* found = nullptr;
  REQUIRE( data.findObject( expected, found ).isSuccess() );
  CHECK( found == object );
  CHECK( object->registry()->identifier() == normalize_path( expected, store.service.rootName() ) );
  REQUIRE( store.service.clearStore().isSuccess() );
  CHECK( data.findObject( expected, found ).isFailure() );
  REQUIRE( data.registerObject( expected, new DataObject ).isSuccess() );
  CHECK( data.findObject( expected, found ).isSuccess() );
}

#endif
