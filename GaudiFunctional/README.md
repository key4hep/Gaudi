# Functional arguments and traits

A functional algorithm declares the values it needs in its `operator()`
signature. It should not have to know how those values are obtained.
**Handles** do that work: a TES handle reads an event-store object; an RNG handle
provides a configured random generator. **Traits** select the handle for each
argument type and any algorithm-base capabilities it needs.

The sequence is the same for both: construct the handles from the algorithm's
input specifications, acquire their values for the current event, then call
`operator()`. Invocation-owned values are destroyed when the call returns or
throws. Existing TES-only algorithms need no changes.

For random numbers there are three independent choices:

- **Distribution:** what to draw, for example `Rndm::Gauss`, optionally configured
  through properties.
- **Seeding:** which reproducible sequence belongs to this event and named input.
  The experiment supplies this policy.
- **Engine storage:** where the mutable engine lives while drawing. Start with
  `PooledRandom`; use `ThreadLocalRandom` only with the stricter contract below.

## Using TES and random inputs together

This example assumes an experiment-provided `ExperimentRandomSeeds<Base>`
extension, described below. The rest uses the installed Gaudi API.

```cpp
#include <Gaudi/Functional/Consumer.h>
#include <Gaudi/Functional/RandomServiceHandle.h>

using namespace Gaudi::Functional;

struct Draw final
    : Consumer<void( int const&, Rndm::Numbers const& ),
               Traits::use_<Random::RandomServiceArguments,
                            Traits::ExtendBaseClass_t<Random::PooledRandom>,
                            Traits::ExtendBaseClass_t<ExperimentRandomSeeds>>> {
  Draw( std::string const& name, ISvcLocator* locator )
      : Consumer{ name, locator,
                  { { "Input", "/Event/RandomInput" },
                    { "Uniform", Rndm::Flat{ 0., 1. } } } } {}

  void operator()( int const& input, Rndm::Numbers const& uniform ) const override {
    info() << input << ": " << uniform.shoot() << endmsg;
  }
};
```

`RandomServiceArguments` selects `RandomServiceHandle` for `Rndm::Numbers`
arguments; other types keep their normal handles. `PooledRandom` adds engine
storage to the algorithm base, and `ExperimentRandomSeeds` adds seeding.
An experiment can put this combination in its default traits.

The input pairs have meanings defined by their handles:

- `{ "Input", "/Event/RandomInput" }` declares a TES location property.
- `{ "Uniform", Rndm::Flat{ 0., 1. } }` names an RNG stream and its distribution.
  `Uniform` is a stream name, **not** a property.

An `EventContext const&` argument needs no constructor specification. There is
no empty-tuple placeholder when mixing context, TES and RNG arguments.

### Configurable distributions

Replace a fixed distribution with a property-backed specification:

```cpp
{ "Gaussian", Random::configurable<Rndm::Gauss, double, double>(
                  { "Mean", 0., "Gaussian mean" },
                  { "Width", 1., "Gaussian standard deviation" } ) }
```

This registers `Mean` and `Width` on the algorithm. Their types and order come
from the explicit template arguments and the distribution constructor:
`Rndm::Gauss(mean, width)`. Constructibility is checked at compile time.
Property names must be unique across the algorithm; values must not change
during concurrent execution.

The handle owns the properties and reads their configured values when acquiring
the generator. No derived-member initialization or deferred user lambda is
needed. Fixed distributions are also owned: constructor temporaries cannot dangle.
Any `IRndmGen::Param` subclass supporting its existing `clone()` contract can be
used, not just a fixed list of distributions.

### Seeding

`ExperimentRandomSeeds<Base>` inherits `Base` and its constructors and supplies:

```cpp
std::vector<long> getSeeds( EventContext const& context, RandomStream stream ) const;
```

It can use `this->name()` and the protected `this->randomStreamName(stream)`
to identify the algorithm and named input. The stream token is a lookup key,
not a stable seed. Derive seeds from the experiment's run/event identity and
stable algorithm/stream names, never from the worker thread, slot, acquisition
order or engine instance. Neither engine-storage extension supplies seeds.

For seeding implemented on the final algorithm rather than a base extension,
add `Traits::DerivedClass_t<MyAlgorithm>`. Providers can then access that
algorithm during acquisition. See the runnable
[examples and tests](../GaudiTestSuite/src/RandomNumber/README.md); their
synthetic event-number policy is not a production seeding recommendation.

### Engine ownership and concurrency

Each live RNG argument holds an exclusive engine lease and a fresh distribution
generator. Acquisition reseeds the engine for the event and named stream.
The generator is destroyed before its lease returns the engine, on normal return
and exception unwinding. Draws take no pool lock.

Use the supplied `Rndm::Numbers const&` only during `operator()`; do not retain
it or a copy for later use. An engine lock alone would not suffice: acquiring
another input must not reseed an engine still used by an earlier argument.

| Storage policy | When to use it | Cost and restrictions |
| --- | --- | --- |
| `PooledRandom<Base>` | General concurrent functional invocation | One pool per named input; short acquire/release locks. Pools grow with simultaneous leases, not configured slots. |
| `ThreadLocalRandom<Base>` | Synchronous calls whose arguments stay on one thread | Caches an engine per stream per participating thread; no steady-state pool locks. Nested use of an already-live stream is rejected. |

For the thread-local policy, use and destroy the argument on the acquiring
thread. Its storage scales with all participating threads during initialization,
not peak concurrent calls. It trades retained storage and a stricter execution
contract for fewer locks; no measured throughput advantage is claimed.

Both policies eagerly create one engine per stream during initialization and
validate service setup. Additional engines are created on demand; service setup
is serialized across pools. Registration closes during initialization.
Initialization/finalization requires quiescent invocations; finalization rejects
live leases and releases held service references. Thread-local caches are
invalidated across reinitialization and algorithm-address reuse.
Overrides of `initialize()` and `finalize()` must chain to the base implementation.

An experiment with different service ownership can implement the handle's owner
contract directly, without either storage extension:

- `registerRandomStream(name)`: register an input during construction.
- `acquireRandomService(stream)`: return an owning lease whose `get()` exposes
  an initialized `IRndmGenSvc*` with an exclusive engine.
- `getSeeds(context, stream)`: return the event/stream seeds.

## Defining other handles

Traits select `InputHandle<T>` and `OutputHandle<T>` independently.
A handle can declare `using configuration_type = MyConfiguration`; its input
specification then becomes `std::pair<std::string, MyConfiguration>`.
Otherwise the existing string-key specification is retained, including vectors
of TES keys for vector handles. The framework forwards an owner pointer, name
and configuration as a tuple to the handle constructor.

Acquisition uses `get(handle, algorithm, context)` through ADL, falling back to
`handle.get()`. Output publication uses `put(handle, value)`.
No RNG-specific invocation path is needed.

Returned references must survive the invocation. Mutable event state must be
exclusive to that invocation; a handle may instead return an invocation-owned
value or borrow immutable state. Handles are constructed before the final
algorithm: they must not access its members at construction time.

`DerivedClass_t<FinalAlgorithm>` enables final-owner access during acquisition.
Initialization validates the dynamic type once, leaving invocation without
runtime type checks. Overrides must call the functional base's `initialize()`.
Ordinary TES, tool and base-provided capabilities do not need this trait.

## Composing traits

`Traits::use_<...>` groups policies into one template argument and applies them
left-to-right. Existing descriptors with `BaseClass`, `InputHandle<T>` and
`OutputHandle<T>` aliases remain supported; nested `use_` lists expand in place.
Only the selected `BaseClass` participates in runtime algorithm inheritance.

Repeated identical selections are harmless; conflicting base, final-owner or
handle selections are compile-time errors. Handle checks happen per data type.
For example, `writeViewFor<T, View>` and `WriteOpaqueFor<U>` compose for different
types, but cannot silently override an incompatible selection for the same type.
Legacy descriptors receive the same checks; arbitrary custom members retain
ordinary C++ lookup rules.

`ExtendBaseClass_t<Wrapper, HasFeature>` wraps the selected base (defaulting to
`Gaudi::Algorithm`). `HasFeature<Base>::value` can suppress duplicate wrapping.
A later `BaseClass_t` cannot discard that extension.

For more specialized transformations, a policy can define
`template<class Previous> struct apply`, inheriting and transforming the previous
descriptor. Do not add `apply` to a legacy descriptor base: derived descriptors
would inherit the transformation too.

`ScalarTransformer<Signature, Traits>` and `MultiScalarTransformer<Signature, Traits>`
also use `DerivedClass_t`, to call the scalar operator and optional `postprocess()`:

```cpp
struct Convert : Gaudi::Functional::ScalarTransformer<
                     std::vector<double>( std::vector<int> const& ),
                     Gaudi::Functional::Traits::DerivedClass_t<Convert>> {
  using ScalarTransformer::ScalarTransformer;
  using ScalarTransformer::operator();
  double operator()( int value ) const { return value; }
};
```

The existing `<Derived, Signature, Traits>` spelling remains a compatibility
adapter that supplies `DerivedClass_t<Derived>`.

For test workloads and coverage, see the
[test-suite guide](../GaudiTestSuite/src/RandomNumber/README.md).
For a possible future replacement of service-backed engine storage, see
[engine configuration and state](doc/random-engine-state.md).
