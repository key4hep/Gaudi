# Functional RNG examples and tests

The installed API and a minimal mixed TES/RNG example are documented in
[GaudiFunctional](../../../GaudiFunctional/README.md). This directory contains
runnable examples and deliberately demanding regression tests, not a recommended
production seed policy.

## Examples

- [RandomServiceConsumer.cpp](RandomServiceConsumer.cpp) has two interleaved
  `Rndm::Numbers` inputs. One Flat distribution is fixed; the other has
  `OtherLowerBound` and `OtherUpperBound` properties.
  The same consumer runs with `PooledRandom` and `ThreadLocalRandom`.
- [ConfiguredRandomConsumer.cpp](ConfiguredRandomConsumer.cpp) combines a TES
  integer input with Flat, Poisson, Gaussian and Exponential generators.
  `PoissonMean`, `GaussMean` and `GaussWidth` are configurable.
  Its final-class seed method, selected through `DerivedClass_t`, deliberately
  overrides the base policy. A second identical Flat distribution checks that
  distinct stream names produce independent sequences.
- [FunctionalRandomProvider.h](FunctionalRandomProvider.h) supplies only the
  test-specific `SyntheticRandomSeeds<Base>` policy. It hashes algorithm and
  stream names and uses the synthetic event ordinal. Production seeding must
  use appropriate run/event identity instead.
- [RandomPoolChecks.cpp](RandomPoolChecks.cpp) probes engine ownership and
  lifecycle errors directly, including the actual functional invocation path.
- [RandomNumberAlg.cpp](RandomNumberAlg.cpp) remains the sequential legacy
  example: direct generator access, local/member wrappers, GaussianTail,
  histograms and NTuples exercise interfaces not replaced by the new examples.

[ConfigurableProviders.cpp](../FunctionalAlgorithms/ConfigurableProviders.cpp)
demonstrates handles without the RNG service: an event-local random draw, an
immutable constant and a checked output. It covers differing input/output
configurations and both base-provided and final-owner capabilities.

## What is checked

The service tests run one thread/one slot and 64 threads/128 slots. Two reentrant
consumers each draw 128 values per input for 2048 events and compare every value
with immutable serial references. Draws from two inputs are interleaved; the
parallel test also requires measured overlapping invocations. This catches
shared-engine reseeding that a test of only one generator would miss.

The mixed-distribution consumer runs in the same jobs. It compares every draw
with serial references made using `shootArray`, while execution interleaves
`shoot()` calls. An odd number of draws per event exercises distribution state
across event boundaries. Four thread-safe histograms are persisted through the
ROOT histogram sink and checked on readback. Tests override the Flat, Gaussian
and Poisson properties rather than testing only defaults.

Ownership probes cover:

- Colliding unencoded names and duplicate/late stream registration.
- Exclusive engines for overlapping acquisitions, and reuse after release.
- Cleanup on normal return, algorithm exceptions and failures while acquiring
  another argument.
- Finalization rejecting live arguments and repopulation while services remain
  initialized. This is not a full application/service-restart test.
- Thread-local same-stream reentrancy rejection, thread affinity, cache
  invalidation and retention of bundles after worker-thread exit.

The tests also run RNG-consuming and RNG-free algorithms sequentially without
a whiteboard. Distribution coverage includes all existing `Rndm` parameter
classes used by the examples; the public handle itself accepts any suitable
`IRndmGen::Param` subclass.

## Running

From a configured Gaudi build with its test environment:

```sh
ctest --output-on-failure -R 'GaudiTestSuite.pytest.functional_algorithms.test_service_random_provider'
ctest --output-on-failure -R 'GaudiTestSuite.pytest.test_randomnumber$'
ctest --output-on-failure -R 'GaudiTestSuite.FunctionalTraits'
```

The service-backed tests require CLHEP; histogram checks also require the
corresponding histogram support. See
[test_service_random_provider.py](../../tests/pytest/functional_algorithms/test_service_random_provider.py)
for the concrete configurations and assertions.

These Gaudi tests establish the framework contracts. They do not establish that
an experiment's seeding policy, conditions integration or downstream algorithms
have been ported successfully; that requires tests in the experiment stack.
