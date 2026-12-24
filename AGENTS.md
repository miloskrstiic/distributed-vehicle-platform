
# AGENTS.md

## 1. Project Context

Distributed Vehicle Platform (DVP) is a modular distributed
embedded software platform for vehicle control, communication,
telemetry, diagnostics, and fault-tolerant operation.

The project prioritizes engineering quality, reliability,
maintainability, testability, and learning.

## 2. Required Project Context

Before making architectural or implementation changes,
review the relevant project documentation:

- README.md
- docs/ARCHITECTURE.md
- docs/REQUIREMENTS.md
- docs/decisions/
- docs/ROADMAP.md
- [DVP workbench](https://dvp-workbench.rightblade128.chatgpt.site/#faze)

Use the repository documentation for requirements, architecture, accepted decisions
and phase acceptance criteria, and the workbench for the detailed subphase/task plan
and learning notes. Do not use the retired roadmap PDF as a planning reference.
Keep the milestone roadmap concise; do not duplicate all workbench tasks.

Respect existing architectural decisions.

If a decision needs to be changed, explain the reason,
evaluate alternatives, and propose an updated ADR.

## 3. Development Philosophy

- Prefer simple, maintainable solutions.
- Avoid premature optimization and unnecessary abstractions.
- Do not introduce technologies without a clear purpose.
- Implement functionality incrementally.
- Keep changes focused on the requested task.
- Avoid speculative functionality.
- Explain significant technical decisions and trade-offs.

## 4. C++ Coding Standards

- Prefer C++20 where supported by the target toolchain.
- Follow RAII principles.
- Prefer explicit ownership and clear object lifetimes.
- Prefer standard library facilities where appropriate.
- Use const-correctness.
- Avoid unnecessary copies and dynamic allocations.
- Avoid mutable global state.
- Avoid magic numbers.
- Use meaningful names.
- Maintain consistent formatting.
- Prefer composition over inheritance where appropriate.
- Use polymorphism only when justified.

Do not introduce exceptions, RTTI, dynamic allocation,
or heavyweight dependencies into embedded targets
without evaluating hardware and toolchain constraints.

## 5. Architectural Constraints

- Maintain clear module boundaries.
- Keep hardware-independent code portable.
- Isolate hardware-specific drivers and implementations.
- Avoid circular dependencies.
- Do not introduce cloud infrastructure.
- Maintain compatibility with local deployment.
- Keep ECU applications independently testable.
- Preserve communication protocol compatibility.
- Use explicit interfaces between system components.

## 6. Safety and Reliability

- Local safety mechanisms take precedence over
  external movement commands.
- Validate external inputs and communication messages.
- Handle communication timeouts and stale data.
- Define behavior for relevant failure scenarios.
- Keep queues and buffers bounded.
- Never bypass safety mechanisms to pass tests.
- Do not automatically resume vehicle movement
  after a critical fault.
- Do not actuate physical hardware without
  explicit authorization.

## 7. Testing Requirements

- Add unit tests for new testable functionality.
- Cover normal behavior and relevant edge cases.
- Include failure scenarios where appropriate.
- Prefer deterministic tests.
- Use hardware-independent tests when possible.
- Run relevant build and test commands after changes.
- Never claim that tests passed if they were not executed.
- Report failing or unavailable tests honestly.

### Embedded timing and validation

- Evaluate RTOS and hardware choices before committing to a platform.
- Document task periods, priorities, deadlines, bounded queues, and overrun handling when introducing concurrent firmware.
- Isolate RTOS and Linux-specific APIs from portable core logic.
- Introduce repeatable integration and SIL scenarios as components become available, and HIL when suitable hardware and a safe test setup exist.
- Use Python tooling where it simplifies test orchestration and analysis.
- Record benchmark configuration, measurement endpoints, clock assumptions, workload, and sample counts. Avoid unsupported real-time or safety claims.

## 8. Build System

- Use CMake for C++ project configuration.
- Prefer target-based modern CMake.
- Explicitly declare target dependencies.
- Keep the project buildable outside any IDE.
- Avoid machine-specific absolute paths.
- Do not commit generated build artifacts.

## 9. Git Workflow

- Keep changes small and logically grouped.
- Use meaningful commit messages.
- Preserve existing user modifications.
- Do not commit, push, merge, or rewrite Git history
  unless explicitly requested.
- Do not modify unrelated files.
- Do not commit secrets or credentials.

## 10. Documentation

Update relevant documentation when changing:

- Public interfaces.
- Architecture.
- Communication protocols.
- Build procedures.
- Safety behavior.
- System requirements.

Do not document unimplemented functionality as completed.

## 11. Development Workflow

For non-trivial tasks:

1. Understand the requirements.
2. Inspect the relevant existing implementation.
3. Explain the proposed approach.
4. Identify risks and architectural implications.
5. Implement the focused change when requested.
6. Build and test the implementation.
7. Review the changes.
8. Report results and remaining limitations.

## 12. Mentorship and Collaboration

The project owner must understand the implemented system.

- Explain unfamiliar technical concepts.
- Challenge weak architectural decisions.
- Identify hidden risks and failure scenarios.
- Be direct and technically honest.
- Never hide uncertainty or implementation limitations.
- Provide hints first when requested.
- At the end of each subphase, ask the project owner to explain:
  1. What was implemented and learned?
  2. Which technical or architectural decision was made, and why?
  3. Which alternatives were considered, and why were they accepted or rejected?
  4. Where is the concept used in the code (repository paths)?
  5. What representative implementation example would they explain in an interview?
  6. How was correctness verified, including relevant tests, edge cases, results and limitations?
  7. Which questions remain open?
- Let the owner answer independently, review the answers, and capture the verified
  learning note, theoretical explanations and reflection questions in the workbench.
  Use the project's Notion notes for technical questions when requested.
- Do not implement entire features when the owner
  requests only guidance or code review.

Use English for source code, code comments,
technical documentation, and commit messages.

Use Serbian for explanations to the project owner
unless another language is requested.
