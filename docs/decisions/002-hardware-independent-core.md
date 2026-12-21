
# ADR 002: Hardware-Independent Core

## Status

Accepted

## Context

The platform must support both physical embedded devices
and software-based simulation environments.

Direct dependencies on hardware drivers would make
application logic difficult to test and reuse.

## Decision

Separate hardware-independent software components
from hardware-specific implementations.

The shared core will contain portable C++ components,
including common types, protocol definitions, validation
logic, and reusable interfaces.

Hardware-specific functionality will be implemented
outside the portable core.

## Alternatives

- Implement application logic directly within firmware.
- Maintain separate implementations for hardware
  and simulation environments.

## Consequences

Positive:

- Hardware-independent unit testing.
- Improved portability.
- Reuse of production logic in simulations.
- Easier hardware replacement.
- Reduced duplication of application logic.

Negative:

- Additional interfaces may be required.
- Abstraction boundaries require careful design.
- Some abstractions may introduce implementation overhead.

Abstractions shall only be introduced where they provide
a meaningful architectural or testing benefit.
