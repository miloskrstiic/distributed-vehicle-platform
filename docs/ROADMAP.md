# Development roadmap

Use this checklist with the [requirements](REQUIREMENTS.md), [architecture](ARCHITECTURE.md)
and [accepted decisions](decisions/). Requirement IDs identify the scope of each
increment. A single phase may address only part of a requirement.

Update checkboxes and status in the PR that supplies the evidence. Link tests,
reports or release tags when closing a phase. If scope changes, record why,
where deferred work moves and which acceptance criteria change. Update the
relevant ADR when an architectural decision changes.

For every phase, keep the host checks green and document how to reproduce the
increment. Start integration and software-in-the-loop (SIL) tests as soon as two
components interact. Hardware tests require explicit authorization, a controlled
setup and an independent physical stop. Record measurement endpoints, clocks and
uncertainty, workload, build mode, hardware and software versions, and sample count.
Set numeric budgets before evaluating results. Record missing evidence as open work.

## 1. Project Foundation

**Complete · v0.1.0 · NFR-01, NFR-02, NFR-06, NFR-07, NFR-10**

Goal: build and test portable logic on Linux without a vehicle.

- [x] Document requirements, module boundaries and the first four ADRs.
- [x] Separate the C++20 core, host demo and test targets in CMake.
- [x] Implement command freshness and cover valid, expired and invalid durations.
- [x] Automate formatting, static analysis, compilation and test discovery.
- [x] Document dependencies, local commands and the development plan.

**Acceptance and verification.** Follow the [README](../README.md) from a clean
build directory. The demo starts, CTest passes eight cases, and both LLVM checks
succeed. The demo also builds with tests disabled.

## 2. Basic Vehicle & Motor Control

**Planned · FR-01, FR-05, FR-08, FR-13, NFR-11**

Goal: control one motor locally with bounded commands and feedback.

- [ ] Define units, command limits, direction changes, timeout semantics and stop states.
- [ ] Implement a portable controller with a fake clock, actuator and encoder.
- [ ] Compare MCU, driver, encoder, toolchain and debugging options. Evaluate bare
      metal, FreeRTOS and Zephyr against timing and memory needs. Record decisions.
- [ ] Cross-compile platform adapters for PWM, direction and encoder sampling.
      Document task budgets, queue limits and overrun handling if concurrent.
- [ ] Verify the independent stop before powered tests. Tune closed-loop speed
      control on a secured bench and record tracking error and stop response.

**Acceptance and verification.** Test startup, forward/reverse, speed changes,
expired input, feedback loss and restart with fakes. Repeat on the bench against
documented limits. Startup stays stopped and critical faults require explicit recovery.

## 3. CAN Bus Communication

**Planned · FR-03, FR-13**

Goal: exchange versioned commands and status between two endpoints.

- [ ] Estimate bus load and choose CAN variant, bitrate and hardware in an ADR.
- [ ] Specify IDs, priorities, units, byte order, valid ranges, periods, expiry and versions.
- [ ] Implement portable codecs and a bounded transport interface with a host fake.
- [ ] Connect two nodes and measure latency, utilization and recovery from bus errors.

**Acceptance and verification.** Check known byte vectors on both endpoints.
Inject truncated, unknown, stale and incompatible frames and disconnect the bus.
Verify rejection, timeout behavior and recovery against the protocol specification.

## 4. Distributed ECU Architecture

**Planned · FR-02, FR-04, FR-12, NFR-01, NFR-08**

Goal: run four independently testable ECU applications.

- [ ] Assign sensor acquisition, vehicle decisions, motor output and gateway forwarding.
- [ ] Define startup order, message ownership, queue capacities and overflow behavior.
- [ ] Validate sensor range and age, filter measurements and publish obstacle status.
- [ ] Run a simulated network, then deploy each application to its selected target.

**Acceptance and verification.** Build each ECU independently. Trace a sensor
event through arbitration to motor output. Restart each node and overload queues.
Check that only the motor ECU drives actuators and local stops survive gateway loss.

## 5. Safety & Fault Tolerance

**Planned · FR-05, FR-08, FR-11, NFR-03**

Goal: make fault handling consistent across nodes while preserving local stops.

- [ ] Map fault sources to severity, detection deadlines, responses and recovery authority.
- [ ] Add heartbeats, watchdog supervision and active and latched fault reporting.
- [ ] Enforce stop precedence and require validation plus authorization after critical faults.
- [ ] Exercise simultaneous faults and verify the physical stop independently of software.

**Acceptance and verification.** Inject stale commands, sensor loss, stalled tasks
and node resets in SIL and on an authorized bench. Measure detection and stop times.
Verify that clearing a fault or reconnecting alone never restarts movement.

## 6. Autonomous & Mission Control

**Planned · FR-04–FR-08**

Goal: execute local driving decisions and cancellable missions.

- [ ] Specify mode transitions, command ownership and arbitration priorities.
- [ ] Implement obstacle responses and fallback for stale or unavailable inputs.
- [ ] Validate mission steps and track progress, completion, failure and cancellation.
- [ ] Exercise manual override and loss of external connectivity in every mode.

**Acceptance and verification.** Replay deterministic routes with obstacles,
invalid transitions and mid-mission cancellation. Demonstrate local autonomy
without a backend and verify that safety overrides every movement source.

## 7. Gateway & Backend

**Planned · FR-03, FR-09–FR-11, NFR-05, NFR-09**

Goal: expose local telemetry and authorized commands over the LAN.

- [ ] Evaluate Linux and SocketCAN, then document gateway transport and reconnection.
- [ ] Bound telemetry buffering and report dropped samples and link health.
- [ ] Define REST and WebSocket contracts, vehicle identity and command authorization.
- [ ] Store telemetry and events locally with timestamps, retention and migration tests.

**Acceptance and verification.** Test denied, malformed and expired requests,
database outages and reconnection. Confirm bounded memory use, visible data gaps,
no replay of expired commands and independent vehicle safety with the backend offline.

## 8. Unified Web Control Center

**Planned · FR-05, FR-07, FR-09–FR-11**

Goal: give operators a clear view of vehicle state and command outcomes.

- [ ] Display live, stale and missing telemetry, ECU health and active faults.
- [ ] Add authorized manual controls, mode changes and mission management.
- [ ] Distinguish requested, acknowledged and rejected actions. Label the software stop.
- [ ] Add history, event filtering and responsive layouts.

**Acceptance and verification.** Run browser scenarios with delayed acknowledgements,
lost connections and insufficient permissions. Confirm stale state is visible,
manual commands expire and a reconnect does not reissue movement.

## 9. Simulation & Advanced Diagnostics

**Planned · FR-11–FR-14, NFR-04, NFR-07, NFR-10**

Goal: reproduce distributed failures and compare performance across revisions.

- [ ] Consolidate virtual ECUs, synthetic sensors and controlled time into reusable scenarios.
- [ ] Record timestamped commands, state transitions and faults. Isolate replay from actuators.
- [ ] Automate repeatable fault injection and report generation, using Python where useful.
- [ ] Compare SIL and controlled hardware-in-the-loop (HIL) results for selected scenarios.

**Acceptance and verification.** Repeat a recorded scenario and compare event order
and expected states. Prove replay cannot reach physical outputs. Publish timing,
jitter, missed deadlines, bus load, CPU, RAM and stop-response measurements with context.

## 10. Advanced Features & Final Engineering

**Planned · FR-13, optional FR-15, all outstanding requirements**

Goal: deliver a reproducible prototype release with documented limits.

- [ ] Audit requirement coverage and resolve or explicitly defer gaps with rationale.
- [ ] Profile representative loads and compare any optimization against the same baseline.
- [ ] Decide whether firmware updates are feasible. If included, verify authenticity,
      stopped-state enforcement, interrupted installation and recovery.
- [ ] Rehearse clean deployment, diagnostics, rollback and the full regression suite.
- [ ] Publish release notes, configuration, test evidence and known limitations.

**Acceptance and verification.** Reproduce the release on a clean setup, review
remaining risks and link each in-scope requirement to evidence. Keep unsupported
timing guarantees and certification claims out of the release.
