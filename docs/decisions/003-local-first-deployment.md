
# ADR 003: Local-First Deployment

## Status

Accepted

## Context

The platform must support vehicle control, monitoring,
diagnostics, and benchmarking without depending on
external cloud infrastructure.

## Decision

Use a local-first deployment architecture.

The backend, web control center, database, monitoring,
and simulation services will operate on a local machine.

Communication between the vehicle and the backend
will use a local area network.

Safety-critical vehicle operations will remain independent
of backend and network availability.

## Alternatives

- Cloud-hosted backend and web application.
- Hybrid local and cloud architecture.

## Consequences

Positive:

- No cloud hosting costs.
- Reduced external dependencies.
- Full control over the development environment.
- Local ownership of telemetry and diagnostic data.
- Offline operation within the local network.

Negative:

- Remote internet access is not available by default.
- Service availability depends on the local machine.
- Local networking must be configured correctly.

Local deployment does not eliminate the need for
authentication, authorization, or communication security.
