
# ADR 004: CAN-Based Communication

## Status

Accepted

## Context

The platform requires communication between multiple
independent embedded control units.

The communication mechanism must support message
prioritization, distributed operation, and error detection.

## Decision

Use a CAN bus as the primary communication mechanism
between embedded ECU units.

Define a custom application-layer protocol above CAN
to specify message identifiers, payload formats,
validation rules, and protocol compatibility.

## Alternatives

- UART-based point-to-point communication.
- Ethernet-based communication.
- RS-485-based communication.

## Consequences

Positive:

- Message prioritization through CAN arbitration.
- Multi-node communication.
- Built-in communication error detection.
- Relevant automotive embedded systems experience.
- Reduced point-to-point wiring complexity.

Negative:

- Limited payload sizes depending on the CAN variant.
- Shared bus bandwidth.
- Additional hardware and physical-layer requirements.
- Application-level timeout and validation mechanisms
  are still required.

The selection of Classic CAN or CAN FD, bus speed,
message frequencies, and hardware components will be
addressed in future architectural decisions.
