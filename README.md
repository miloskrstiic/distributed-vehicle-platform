# Distributed Vehicle Platform

A modular distributed embedded software platform for autonomous vehicle control, communication, telemetry, diagnostics, and fault-tolerant operation.

## Project overview

DVP is an experimental vehicle platform for developing and validating distributed embedded software on a small physical vehicle in a controlled environment. Vehicle control and safety remain local, independent of the gateway, backend, and internet access.

## Target architecture

- Sensor ECU: sensor acquisition, validation, filtering, and obstacle detection.
- Vehicle Control ECU: operating modes, command arbitration, and mission logic.
- Motor Control ECU: actuator ownership, closed-loop speed control, and local safe-stop.
- Telemetry/Gateway ECU: CAN-to-LAN bridge and bounded telemetry buffering.
- Portable C++ core: shared protocol, validation, and hardware-independent logic.
- Local backend and web control center: authorized commands, monitoring, and history.
- Verification environment: host tests, simulated ECUs, fault injection, and controlled hardware tests.

## Technology stack and engineering priorities

| Area | Planned approach |
| --- | --- |
| Core and firmware | C++20 where supported, CMake, hardware abstraction |
| Embedded execution | Evaluate FreeRTOS and Zephyr against selected MCU and timing requirements |
| Communication | Physical CAN, documented application protocol |
| Gateway | Evaluate embedded Linux and SocketCAN on compatible hardware |
| Testing | GoogleTest, CTest, GitHub Actions, Python test tooling |
| Validation | Integration tests, SIL, HIL, event replay |
| Performance | Latency, timing jitter, deadline misses, CAN load, CPU/RAM, fault and stop response |
| Local control center | C++ backend, PostgreSQL, React/TypeScript |

Exact hardware, RTOS, toolchain, CAN parameters, and quantitative timing targets remain subject to validation.

## Development roadmap

1. Project Foundation
2. Basic Vehicle & Motor Control
3. CAN Bus Communication
4. Distributed ECU Architecture
5. Safety & Fault Tolerance
6. Autonomous & Mission Control
7. Gateway & Backend
8. Unified Web Control Center
9. Simulation & Advanced Diagnostics
10. Advanced Features & Final Engineering

Testing and performance measurement begin with individual components and continue throughout development. OTA is an optional advanced feature.

## Current project status

Project Foundation is in progress. The owner has reported a working local CMake host build, Bash run script, and initial command-freshness logic. These implementation files are not yet present in the remote foundation snapshot. Automated tests and CI remain upcoming milestones.

## Build and run

Once the foundation implementation is available in the checkout, run from the repository root on Linux with Bash, CMake, and a compatible C++ toolchain:

```bash
./scripts/run.sh
```

Equivalent manual workflow (for the host demo):

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
./build/apps/host_demo/dvp_host_demo
```

CTest instructions will be verified when the test target is integrated.

## Documentation

- [Architecture](docs/ARCHITECTURE.md)
- [System requirements](docs/REQUIREMENTS.md)
- [Architecture decision records](docs/decisions/)
- [Development and collaboration guidelines](AGENTS.md)

## Limitations

DVP is a learning and research prototype for controlled testing. It is not intended for public roads, certified functional safety, or production automotive deployment. No hard real-time guarantees or benchmark claims are made without supporting evidence.
