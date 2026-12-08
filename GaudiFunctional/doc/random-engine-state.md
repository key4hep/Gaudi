# Separate engine configuration from random state

This is a possible future design, not the current API. For the current handle
contract, see the [functional API guide](../README.md).

The current pools accommodate the service-backed interface; pooling is not a
fundamental requirement for random-number generation. A future design could
separate three responsibilities:

- **One-time engine configuration:** engine selection and fixed settings,
  validated during initialization and immutable during execution. This can be
  shared; a service may still provide configuration and factories.
- **Mutable engine state:** independently owned state initialized from event/stream
  seeds and advanced as random numbers are drawn. Creating this state need not
  involve registering or initializing a new service.
- **Distribution configuration and state:** parameters describe how engine draws
  are shaped into the requested distribution. Distribution implementations may
  also cache intermediate values, so their mutable state must be isolated and
  reset or recreated together with the engine for reproducible invocations.

This could allow each invocation to construct a self-contained engine and its
distributions, sharing only immutable configuration. The current implementation
already constructs fresh distribution generators per invocation; it reuses the
services and engines. Since it also reseeds engines on every invocation, compare
pool acquisition plus reseeding against direct construction from the desired
seeds, avoiding redundant default initialization. A short seed does not imply
cheap initialization: engine state can be large. Benchmark before replacing the
pools; no performance advantage for direct construction has yet been established.
