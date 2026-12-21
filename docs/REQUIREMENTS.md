# Distributed Vehicle Platform - System Requirements

## 1. Project Objective

Develop a modular distributed embedded software platform
for vehicle control, autonomous operation, communication,
telemetry, diagnostics, and fault-tolerant execution.

The first physical implementation is a small experimental
autonomous vehicle operating in a controlled environment.

## 2. Functional Requirements

### FR-01: Vehicle Control

- The system shall support forward and backward movement.
- The system shall support directional control.
- The system shall support configurable vehicle speed.
- The system shall provide closed-loop motor speed control.
- The system shall support controlled vehicle stopping.

### FR-02: Distributed ECU Architecture

- The system shall consist of four independent ECU units:
  - Sensor ECU
  - Vehicle Control ECU
  - Motor Control ECU
  - Telemetry and Gateway ECU
- Each ECU shall have clearly defined responsibilities.
- ECU units shall communicate through a CAN bus.

### FR-03: Communication

- The system shall implement a custom CAN application protocol.
- Communication messages shall have defined identifiers,
  priorities, payload formats, and validation rules.
- The system shall support command and status messages.
- The system shall detect communication failures.
- The protocol shall support versioning.

### FR-04: Sensor Processing

- The system shall acquire sensor measurements.
- Sensor measurements shall be validated before use.
- The system shall detect obstacles within its supported
  operating conditions.
- Invalid and stale sensor measurements shall be detected.

### FR-05: Manual Control Mode

- The operator shall be able to control vehicle movement
  through the local control center.
- Movement commands shall be validated.
- The vehicle shall stop when manual movement commands
  expire or communication is lost.

### FR-06: Autonomous Control Mode

- The vehicle shall make movement decisions locally.
- The vehicle shall react to detected obstacles within
  supported operating conditions.
- Autonomous operation shall not require an active
  connection to the backend.

### FR-07: Mission Control Mode

- The operator shall be able to define and launch missions.
- The system shall track mission execution progress.
- Missions shall support completion, cancellation,
  and failure states.
- Local safety mechanisms shall override mission commands.

### FR-08: Fault Detection and Recovery

- The system shall support ECU heartbeat monitoring.
- The system shall implement watchdog mechanisms.
- The system shall detect unavailable ECU units.
- The system shall expose active fault information.
- Critical faults shall trigger an appropriate safe-stop
  response.
- Recovery from a critical fault shall require validation
  and explicit authorization before movement resumes.

### FR-09: Telemetry

- The system shall collect available vehicle telemetry.
- Telemetry shall include motor status, sensor measurements,
  ECU status, communication status, and system metrics.
- Telemetry shall be available in real time.
- Historical telemetry shall be stored locally.

### FR-10: Local Control Center

- The system shall provide a responsive web interface.
- The interface shall support vehicle mode selection.
- The interface shall support manual vehicle control.
- The interface shall support mission management.
- The interface shall display telemetry and ECU status.
- The interface shall display diagnostic information.
- The interface shall support a software stop request.
- The interface shall distinguish current, stale,
  and unavailable vehicle data.

### FR-11: Diagnostics

- The system shall record significant system events.
- Diagnostic records shall identify their source.
- The system shall expose active and historical faults.
- The system shall support event filtering and analysis.

### FR-12: Simulation

- The system shall support hardware-independent testing.
- The simulator shall provide virtual ECU components.
- The simulator shall generate synthetic sensor data.
- The system shall support software-in-the-loop testing.
- The simulator shall support fault injection.
- SIL scenarios shall support repeatable execution with controlled time and inputs where practical.
- HIL scenarios shall exercise actual controllers against controlled simulated inputs and observed outputs when suitable hardware and a safe setup are available.

### FR-13: Performance Monitoring

- The system shall measure command latency.
- The system shall monitor CAN bus utilization.
- The system shall monitor ECU resource usage where supported.
- The system shall measure fault detection response times.
- The system shall measure task execution duration, period jitter, and deadline misses for timing-critical tasks where supported.
- The system shall measure safe-stop response under defined controlled conditions.
- Benchmark results shall be reproducible and documented with measurement endpoints, timebase, hardware/software configuration, workload, build mode, and sample counts.

### FR-14: Black Box and Event Replay

- The system shall record significant commands,
  state transitions, and faults.
- Recorded events shall include relevant timestamps.
- The system shall support offline event analysis.
- Event replay shall not issue movement commands
  to the physical vehicle.

### FR-15: Firmware Updates (Advanced)

- The platform should support local firmware updates.
- Firmware authenticity shall be verified before installation.
- Firmware updates shall be performed while the vehicle
  is stopped and movement is disabled.
- The system should support rollback or recovery
  after an unsuccessful firmware update.

Implementation depends on selected hardware capabilities.

## 3. Non-Functional Requirements

### NFR-01: Modularity

Components shall have clearly defined responsibilities
and explicit interfaces.

### NFR-02: Portability

Hardware-independent components shall be executable
on supported host and embedded platforms. Hardware-dependent
operations shall be isolated behind explicit platform interfaces.

### NFR-03: Reliability

The system shall handle invalid inputs, communication
failures, and component restarts in a controlled manner.

### NFR-04: Performance

Communication latency, resource usage, and execution
timing shall be measured and documented.

Quantitative timing and resource budgets shall be derived from
system requirements, selected hardware capabilities, and baseline
measurements. Cross-node timing measurements shall account for
sampling and clock uncertainty.

### NFR-05: Security

External commands shall be authenticated and authorized.

Untrusted, invalid, and expired commands shall be rejected.

### NFR-06: Maintainability

The source code shall follow consistent coding standards
and documented architectural boundaries.

### NFR-07: Testability

Core functionality shall support automated unit testing.

Communication and ECU interactions shall support
integration testing. Verification shall include repeatable fault
scenarios, SIL and controlled HIL where appropriate. Python tooling
should support scenario orchestration and analysis when beneficial.

### NFR-08: Resource Efficiency

Embedded software shall operate within the resource
constraints of the selected hardware.

Queues and buffers shall have defined capacity limits.

### NFR-09: Local Deployment

The platform shall operate within a local network.

Cloud infrastructure, public hosting, and an active
internet connection shall not be required during
normal operation.

### NFR-10: Reproducibility

The project shall provide documented build procedures,
dependency requirements, and test instructions. Automated scenarios
and benchmark results shall record sufficient setup and configuration
details for reproduction.

### NFR-11: Timing and Predictability

Timing-critical tasks shall have documented periods, deadlines,
execution budgets, and overrun behavior. Scheduling and resource
contention shall be evaluated on the selected platform. Timing
violations shall be detectable where required by the control and
safety design. Measured timing evidence shall not be presented as
a hard real-time guarantee without suitable analysis.

## 4. Safety Requirements

- The default motor state shall be stopped.
- Local safety mechanisms shall override movement requests.
- Invalid or expired movement commands shall be rejected.
- Critical communication failures shall trigger safe-stop.
- A physical motor-stop mechanism shall operate
  independently of software and network communication.
- The vehicle shall not automatically resume movement
  following a critical fault.
- Physical testing shall take place in controlled
  environments under appropriate supervision.

## 5. Project Constraints

- C++ is the primary implementation language.
- Linux is the primary host development environment.
- CAN is the primary embedded communication mechanism.
- The system is intended for local deployment.
- Hardware-specific decisions remain subject to validation.
- The initial vehicle is an experimental prototype,
  not a production automotive system.

## 6. Requirement Verification

Each requirement shall be associated with appropriate
verification methods:

- Unit testing
- Integration testing
- Simulation
- Controlled hardware testing, including bench and HIL scenarios
- Automated scenario execution and recorded benchmark evidence
- Performance benchmarking
- Code review

Requirement status and acceptance criteria shall be
tracked throughout development.

## 7. Document Status

Status: Proposed requirements, revision 1.1.

Requirements may be refined based on hardware selection,
technical constraints, and engineering validation.
