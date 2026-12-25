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

## Current project status

Phase 1 (Project Foundation, v0.1.0) provides a Linux host build, a portable
`dvp_core` library, a startup demo, eight unit tests and automated quality checks.
The demo prints startup messages. It does not control hardware.
The first core function, `isCommandFresh`, accepts a command only when
`0 ms <= elapsed < timeout`. A negative age or nonpositive timeout always fails.

Basic Vehicle & Motor Control has started with the portable motor command and
feedback models. See the [development roadmap](docs/ROADMAP.md) for all ten
phases, their acceptance criteria and verification steps.

### Motor command and feedback

`dvp::MotorCommand::target_rpm` and `dvp::MotorState::measured_rpm` use
whole RPM at the drive output shaft. A positive value corresponds to forward
vehicle motion and a negative value corresponds to reverse motion.
A default command requests zero RPM. A default state has unavailable feedback.
A measured zero reports zero at the measurement's resolution.

The command receiver supplies inclusive `dvp::MotorCommandLimits`. The interval
must contain zero and defaults to `[0, 0]`, which permits only a stop request.
`dvp::isMotorCommandValid` rejects invalid limits and out-of-range commands.
Command limits do not filter measured speed. This model checks the configured
command range and represents available feedback without selecting hardware
limits or implementing actuation.

## Repository layout

| Path | Purpose |
| --- | --- |
| `CMakeLists.txt` | Host targets and test configuration |
| `core/include/dvp/`, `core/src/` | Portable public headers and implementation |
| `apps/host_demo/` | Host executable linked to the core |
| `tests/` | GoogleTest dependency and CTest discovery |
| `scripts/` | Build, demo and static analysis commands |
| `.clang-format`, `.clang-tidy` | C++ formatting and analysis rules |
| `.github/workflows/ci.yml` | GitHub Actions checks |
| `docs/` | Requirements, architecture, decisions and roadmap |

## Linux prerequisites

- Bash, Git, CMake 3.20 or newer, Make or Ninja, and a C++20 compiler.
  The local reference build used GCC 15.2 and CMake 4.2.3.
- With tests enabled (the default), CMake uses Git to fetch GoogleTest
  v1.17.0 from GitHub on first configuration. This requires network access
  and a C compiler. For an offline build with tests, add
  `-DFETCHCONTENT_SOURCE_DIR_GOOGLETEST=/path/to/googletest` pointing to
  a local checkout of that version.
- Quality checks use `clang-format-21` and `clang-tidy-21`. Both are optional
  for a normal build.

## Build and run

Run all commands from the repository root. For a quick Debug build and demo,
run `./scripts/run.sh`. The script reuses the CMake cache in `build/` and
does not run CTest.

For a fresh checkout with tests and a compilation database for static analysis, run

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build --parallel
./build/apps/host_demo/dvp_host_demo
```

For a demo-only build without GoogleTest, use a separate directory.

```bash
cmake -S . -B build-demo -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=OFF
cmake --build build-demo --parallel
./build-demo/apps/host_demo/dvp_host_demo
```

## Run tests

After the test-enabled build, run

```bash
ctest --test-dir build --output-on-failure --no-tests=error
```

CTest discovers each GoogleTest case individually. The suite covers command
freshness, default motor values, inclusive command limits, invalid
configurations, and the distinction between unavailable and zero feedback.

## Check formatting and static analysis

```bash
git ls-files -z -- '*.cpp' '*.hpp' | xargs -0 -r clang-format-21 --style=file --dry-run --Werror
./scripts/check-tidy.sh build
```

The formatting check leaves files unchanged. The analysis script uses
`build/compile_commands.json` to check tracked C++ sources and their project
headers. It enables Clang Static Analyzer, bugprone, performance and portability
checks. Reported warnings fail the check. Stage new sources before running
these commands and regenerate the compilation database after changing targets.

## Continuous integration

On pushes and pull requests, [GitHub Actions](.github/workflows/ci.yml) runs
three independent jobs. Ubuntu 24.04 builds the Debug targets and runs CTest,
which fails if no tests are discovered. Ubuntu 26.04 checks formatting and
runs static analysis in separate jobs using LLVM 21.

## Documentation

- [Architecture](docs/ARCHITECTURE.md)
- [System requirements](docs/REQUIREMENTS.md)
- [Architecture decision records](docs/decisions/)
- [Development and collaboration guidelines](AGENTS.md)

## Limitations

DVP is a learning and research prototype for controlled testing. It is not intended for public roads, certified functional safety, or production automotive deployment. No hard real-time guarantees or benchmark claims are made without supporting evidence.
