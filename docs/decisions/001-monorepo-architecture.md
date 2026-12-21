
# ADR 001: Monorepo Architecture

## Status

Accepted

## Context

The platform consists of multiple interconnected components,
including ECU firmware, shared libraries, a gateway,
backend services, a web interface, and simulation tools.

These components share communication contracts and must
remain compatible throughout development.

## Decision

Use a monorepo to manage all platform components
within a single Git repository.

Each component will maintain clearly defined
responsibilities and independent build targets where needed.

## Alternatives

- Separate repositories for each component.
- Separate repositories for embedded and backend systems.

## Consequences

Positive:

- Simplified dependency management.
- Easier cross-component changes.
- Consistent communication protocol definitions.
- Centralized documentation and CI configuration.
- Simplified integration testing.

Negative:

- The repository will grow over time.
- CI pipelines may become more complex.
- Strong modular boundaries must be maintained manually.

A monorepo does not imply that all components must share
the same executable, deployment process, or build system.
