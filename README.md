# OAS Emulator

## Overview

OAS Emulator is a Qt-based multi-instance TCP server application used for simulating OAS (Obstacle Avoidance Sonar) devices.

The application generates and transmits ISA200-compatible OAS messages such as:

- ISADI
- ISAMI (future support)

over TCP sockets for testing and integration with underwater vehicle systems.

The emulator is designed for:

- UUV testing
- Sensor gateway development
- MQTT integration
- Docker-based deployments
- Multi-OAS simulation

---

# Features

- Qt GUI-based OAS simulator
- Supports 6 independent OAS instances
- TCP server architecture
- Configurable distance, energy, correlation, and temperature
- NMEA checksum generation
- ISA200 message format support
- Real-time periodic telemetry streaming
- Compatible with Docker-based OAS Gateway

---

# Supported Message Format

Example:

```text
$ISADI,37.500,M,0.5698,0.5198,26.3,C*4A