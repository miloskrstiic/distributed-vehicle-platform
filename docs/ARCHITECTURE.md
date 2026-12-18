
# Distributed Vehicle Platform - Architecture

## 1. System Overview

Distributed Vehicle Platform (DVP) is a modular distributed
embedded software platform designed for vehicle control,
communication, telemetry, diagnostics, and fault-tolerant operation.

The first physical implementation is a small experimental
autonomous vehicle.

The platform combines embedded firmware, distributed
communication, hardware-independent software components,
backend services, and a web-based control center.

## 2. Design Principles

- Modularity
- Separation of concerns
- Hardware abstraction
- Dependency inversion where appropriate
- Fault tolerance
- Testability
- Maintainability
- Resource efficiency

## 3. System Components

### 3.1 Sensor ECU

Responsible for:

- Sensor data acquisition
- Sensor data validation
- Signal filtering
- Obstacle detection
- Sensor diagnostics

### 3.2 Vehicle Control ECU

Responsible for:

- Vehicle state management
- Decision-making
- Driving mode management
- Autonomous control
- Mission execution
- Command arbitration

### 3.3 Motor Control ECU

Responsible for:

- Motor actuation
- Speed and direction control
- Encoder data acquisition
- PID control
- Local safety mechanisms
- Motor diagnostics

### 3.4 Telemetry and Gateway ECU

Responsible for:

- CAN and network communication
- Telemetry aggregation
- Communication with the backend
- Command forwarding
- Bounded data buffering

### 3.5 Shared Core

Provides hardware-independent software components:

- Common data types
- Communication protocol definitions
- Serialization and deserialization
- Error definitions
- Reusable interfaces

The shared core must not depend on specific hardware,
operating systems, or peripheral drivers.

### 3.6 Backend

Responsible for:

- Vehicle communication
- Vehicle identification
- Command management
- Telemetry persistence
- REST API
- WebSocket communication
- Authentication and authorization

### 3.7 Web Control Center

Provides a unified interface for:

- Manual vehicle control
- Autonomous mode management
- Mission management
- Real-time telemetry
- ECU monitoring
- Diagnostics and event history

### 3.8 Simulation Environment

Provides:

- Virtual ECU components
- Simulated sensor data
- Software-in-the-loop testing
- Fault injection
- Event replay

## 4. Communication Architecture

The embedded ECU components communicate through a CAN bus.

A custom application-layer protocol defines message
identifiers, payload formats, priorities, validation rules,
and compatibility requirements.

The gateway connects the embedded network to the backend
through an IP-based network.

The backend exposes REST and WebSocket interfaces to the
web control center.

## 5. Vehicle Operating Modes

- Manual
- Autonomous
- Mission

Mode transitions and movement commands must be validated
by the vehicle control system.

Local safety mechanisms take precedence over all
external movement commands.

## 6. Safety and Fault Tolerance

The platform will implement:

- Heartbeat monitoring
- Watchdog mechanisms
- Communication timeouts
- Stale data detection
- Fault reporting
- Safe-stop behavior
- Controlled recovery

The motor controller must perform local safety checks
independently of the backend and gateway.

A physical motor-stop mechanism must operate independently
of network communication.

The vehicle is an experimental prototype intended for
controlled testing environments, not public roads.

## 7. Dependency Rules

- Hardware-independent logic must remain portable.
- Hardware drivers are isolated from application logic.
- ECU applications may depend on shared libraries.
- Shared libraries must not depend on ECU applications.
- The simulator must reuse portable production logic.
- Backend availability must not be required for local safety.

## 8. Development Strategy

The platform will be developed incrementally.

Each development phase must deliver a functional,
testable, and documented system increment.

Hardware selection, communication parameters, and other
implementation-specific decisions will be documented
as Architecture Decision Records (ADRs).

## 9. Architecture Status

Status: Proposed initial architecture.

This document will evolve throughout development.
Implementation-specific decisions must be validated
before being finalized.

## 10. Deployment Architecture

The platform is designed for local deployment.

The backend, web control center, database, monitoring,
benchmarking, and simulation services run on a local
development machine.

The vehicle communicates with the backend through a
local area network (LAN).

The platform does not require cloud infrastructure,
public web hosting, or an active internet connection
during normal operation.

All safety-critical vehicle operations remain independent
of the backend and network availability.