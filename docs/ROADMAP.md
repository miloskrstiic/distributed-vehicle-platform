# Development roadmap

Use this version-controlled milestone checklist with the [requirements](REQUIREMENTS.md),
[architecture](ARCHITECTURE.md) and [accepted decisions](decisions/). Requirement IDs
identify the scope of each increment. A single phase may address only part of a requirement.

The [DVP workbench](https://dvp-workbench.rightblade128.chatgpt.site/#faze) contains
our detailed working plan, subphases, tasks, priorities, learning material and local
progress. This file defines durable engineering scope and acceptance criteria. The
number of checklist items here need not match the number of subphases or tasks in
Sites. Add or split tasks there as needed without duplicating every task in GitHub.
Use the current repository documentation and workbench for planning. The former
roadmap PDF is retired and does not need to be updated. If a plan conflicts with
requirements or an accepted ADR, resolve the discrepancy explicitly before implementation.
The workbench is a project tracker, separate from the vehicle's local control center.

Update milestone checkboxes and status alongside the change that supplies the evidence.
Record task progress and learning notes in the workbench. Link tests,
reports or release tags when closing a phase. If scope changes, record why,
where deferred work moves and which acceptance criteria change. Update the
relevant ADR when an architectural decision changes.

For every phase, keep the host checks green and document how to reproduce the
increment. Start integration and software-in-the-loop (SIL) tests as soon as two
components interact. Hardware tests require explicit authorization, a controlled
setup and an independent physical stop. Record measurement endpoints, clocks and
uncertainty, workload, build mode, hardware and software versions, and sample count.
Set numeric budgets before evaluating results. Record missing evidence as open work.
At the end of each subphase, review what was implemented and learned, decisions,
alternatives, code locations, a representative example, verification and open questions.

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

**In progress · FR-01, FR-05, FR-08, FR-13, NFR-11**

Goal: control one motor locally with bounded commands and feedback.

- [x] **2.1 Command and motor state:** Define units, measurement location, signed
      direction, configurable limits and invalid-input behavior. Model commanded
      and measured speed separately, including unavailable feedback and stopped
      defaults. Verify with host unit tests.
- [ ] **2.2 HAL and interfaces:** Define portable clock, encoder and actuator
      contracts, ownership, sample validity and adapter error reporting.
- [ ] **2.3 Motor simulation and SIL:** Reuse the controller with a controlled
      clock, simulated motor and encoder, repeatable signals and injected faults.
- [ ] **2.4 Portable motor controller:** Document transitions, direction changes,
      initial/reset behavior and the deterministic control step. Confirm a stopped
      state before reversing as required by the selected drive.
- [ ] **2.5 Closed-loop PID:** Define sampling time, output limits, saturation,
      integral anti-windup and reset behavior. Verify the response in SIL before
      tuning on physical hardware.
- [ ] **2.6 Command expiry and local safe-stop:** Reuse command freshness,
      distinguish invalid/expired commands and missing feedback, invalidate stale
      targets and require explicit recovery plus a new command after critical faults.
- [ ] **2.7 MCU and execution model:** Compare MCU, motor driver, encoder,
      toolchain and debugging options. Evaluate bare metal, FreeRTOS and Zephyr
      against timing and memory needs. Record the ADR, periods, deadlines,
      priorities, execution budgets, bounded queues and overrun handling as applicable.
- [ ] **2.8 Platform adapters and physical model:** Cross-compile PWM, direction,
      encoder and clock adapters. Verify independent physical stop and an approved,
      secured test setup before any powered tests. Confirm direction, feedback
      conversion and controlled motion before tuning the regulator.
- [ ] **2.9 Regression and performance:** Consolidate GoogleTest/CTest scenarios
      introduced throughout phase 2. Record tracking error, stop response, control
      loop period, execution duration, jitter and deadline misses; keep SIL and
      authorized bench measurements separate.

**Acceptance and verification.** Test startup, forward/reverse, speed changes,
expired input, feedback loss and restart with fakes. Repeat on the bench against
documented limits. Startup stays stopped and critical faults require explicit recovery.

## 3. CAN Bus Communication

**Planned · FR-03, FR-13**

Goal: exchange versioned commands and status between two endpoints.

- [ ] Estimate bus load and choose CAN variant, bitrate and hardware in an ADR.
- [ ] Specify IDs, priorities, units, byte order, valid ranges, periods, expiry and versions.
- [ ] Implement portable codecs and a bounded transport interface with a host fake.
- [ ] Specify sequence handling, duplicate rejection, local expiry and restart/resynchronization.
- [ ] Verify command, status and heartbeat exchange in simulation using independent reference vectors.
- [ ] Implement target CAN adapters and connect two compatible physical nodes under approved conditions.
- [ ] Automate interruption/recovery scenarios and measure latency, utilization and bus error recovery.

**Acceptance and verification.** Check known byte vectors on both endpoints.
Inject truncated, unknown, stale and incompatible frames and disconnect the bus.
Verify rejection, timeout behavior and recovery against the protocol specification.

## 4. Distributed ECU Architecture

**Planned · FR-02, FR-04, FR-12, NFR-01, NFR-08**

Goal: run four independently testable ECU applications.

- [ ] Assign sensor acquisition, vehicle decisions, motor output and passive gateway telemetry; build each ECU independently.
- [ ] Define startup order, message ownership, queue capacities and overflow behavior.
- [ ] Extend the protocol for sensor data, obstacle events, stop, fault reports and metrics; recheck bus budget and compatibility.
- [ ] Evaluate scheduling, blocking and priority inversion where applicable.
- [ ] Calibrate selected distance/IMU sensors; validate range and age, filter measurements and publish obstacle status.
- [ ] Implement local Vehicle decisions and map speed/direction requests to the selected drive geometry while preserving exclusive Motor ECU actuator ownership.
- [ ] Aggregate telemetry without placing the Gateway in the local safety path.
- [ ] Run a simulated network, then deploy each application to its selected target and measure timing and resource budgets.

**Acceptance and verification.** Build each ECU independently. Trace a sensor
event through arbitration to motor output. Restart each node and overload queues.
Check that only the motor ECU drives actuators and local stops survive gateway loss.

## 5. Safety & Fault Tolerance

**Planned · FR-05, FR-08, FR-11, NFR-03**

Goal: make fault handling consistent across nodes while preserving local stops.

- [ ] Map fault sources to severity, detection deadlines, responses and recovery authority.
- [ ] Define INITIALIZING, READY, RUNNING, DEGRADED and SAFE_STOP states and test allowed and forbidden transitions.
- [ ] Add heartbeats and watchdog supervision based on actual task progress; distinguish active and latched faults and record fault lifecycles.
- [ ] Enforce stop precedence and require validation plus authorization after critical faults.
- [ ] Exercise individual and simultaneous faults in SIL; verify independent physical stop and record detection and stopping times on an authorized bench.

**Acceptance and verification.** Inject stale commands, sensor loss, stalled tasks
and node resets in SIL and on an authorized bench. Measure detection and stop times.
Verify that clearing a fault or reconnecting alone never restarts movement.

## 6. Autonomous & Mission Control

**Planned · FR-04–FR-08**

Goal: execute local driving decisions and cancellable missions.

- [ ] Specify mode transitions, command ownership and arbitration priorities.
- [ ] Implement local manual command validation and expiry.
- [ ] Implement local autonomous obstacle responses within a defined test zone and fallback for stale or unavailable inputs.
- [ ] Define a bounded mission model and validate its entire plan before execution.
- [ ] Track individual runs, progress, completion, failure and cancellation, including cancellation at step boundaries.
- [ ] Exercise manual override and loss of external connectivity in every mode.

**Acceptance and verification.** Replay deterministic routes with obstacles,
invalid transitions and mid-mission cancellation. Demonstrate local autonomy
without a backend and verify that safety overrides every movement source.

## 7. Gateway & Backend

**Planned · FR-03, FR-09–FR-11, NFR-05, NFR-09**

Goal: expose local telemetry and authorized commands over the LAN.

- [ ] Evaluate Linux and SocketCAN, implement the selected gateway adapter and document target deployment.
- [ ] Specify LAN transport, vehicle identity and session lifetime; register vehicles in the local C++ backend.
- [ ] Bound telemetry buffering and report dropped samples and link health.
- [ ] Define REST and WebSocket contracts and enforce authentication, authorization and input limits on both paths.
- [ ] Implement the command lifecycle from client to CAN, including correlation, expiry, explicit rejection and execution evidence distinct from acknowledgement.
- [ ] Store telemetry, missions and events locally in PostgreSQL with timestamps, retention and migration tests.
- [ ] Implement bounded REST history queries and WebSocket live subscriptions; test reconnection, database outages and gateway resource usage.

**Acceptance and verification.** Test denied, malformed and expired requests,
database outages and reconnection. Confirm bounded memory use, visible data gaps,
no replay of expired commands and independent vehicle safety with the backend offline.

## 8. Unified Web Control Center

**Planned · FR-05, FR-07, FR-09–FR-11**

Goal: give operators a clear view of vehicle state and command outcomes.

- [ ] Build the local React/TypeScript client with operator session and vehicle context.
- [ ] Display live, stale and missing telemetry, ECU health and active faults.
- [ ] Add authorized manual controls with bounded renewal, mode changes and local autonomous status.
- [ ] Implement mission editing, validation, run tracking and cancellation.
- [ ] Distinguish requested, acknowledged and rejected actions. Label the software stop.
- [ ] Add history, event filtering and responsive layouts; verify end-to-end behavior on desktop and phone in the LAN.

**Acceptance and verification.** Run browser scenarios with delayed acknowledgements,
lost connections and insufficient permissions. Confirm stale state is visible,
manual commands expire and a reconnect does not reissue movement.

## 9. Simulation & Advanced Diagnostics

**Planned · FR-11–FR-14, NFR-04, NFR-07, NFR-10**

Goal: reproduce distributed failures and compare performance across revisions.

- [ ] Consolidate virtual ECUs, controlled time and transport into reusable scenarios.
- [ ] Extend the motion model and synthetic sensors only as needed for verification.
- [ ] Record versioned, timestamped commands, state transitions and faults with bounded storage and visible data loss.
- [ ] Implement isolated event replay and compare traces across revisions.
- [ ] Automate repeatable fault injection and report generation, using Python where useful.
- [ ] Establish an authorized HIL setup and compare SIL and HIL results for selected scenarios, reporting model limitations separately.

**Acceptance and verification.** Repeat a recorded scenario and compare event order
and expected states. Prove replay cannot reach physical outputs. Publish timing,
jitter, missed deadlines, bus load, CPU, RAM and stop-response measurements with context.

## 10. Advanced Features & Final Engineering

**Planned · FR-13, optional FR-15, all outstanding requirements**

Goal: deliver a reproducible prototype release with documented limits.

- [ ] Audit requirement coverage and resolve or explicitly defer gaps with rationale.
- [ ] Establish a reproducible end-to-end performance baseline.
- [ ] Run stress and endurance tests; profile measured bottlenecks and compare any optimization against the same baseline.
- [ ] Decide whether firmware updates are feasible. If included, verify authenticity,
      stopped-state enforcement, interrupted installation and recovery.
- [ ] Rehearse clean deployment, diagnostics, rollback and the full regression suite.
- [ ] Rehearse the demonstration and publish release notes, configuration, test evidence and known limitations.

**Acceptance and verification.** Reproduce the release on a clean setup, review
remaining risks and link each in-scope requirement to evidence. Keep unsupported
timing guarantees and certification claims out of the release.
