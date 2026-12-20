# Multitasking Sensor Hub with FreeRTOS

## Project Overview

An ESP32-based real-time multitasking system using FreeRTOS and an MPU6050 accelerometer.

The system uses three independent tasks to read sensor data, control an LED heartbeat, and periodically report system information through the Serial Monitor.

## Hardware Requirements

- ESP32 Development Board
- MPU6050 Accelerometer
- USB cable

## Pin Configuration

| Component | ESP32 Pin |
|---|---|
| MPU6050 SDA | GPIO 21 |
| MPU6050 SCL | GPIO 22 |
| MPU6050 VCC | 3.3V |
| MPU6050 GND | GND |
| Onboard LED | GPIO 2 |

## Task Architecture

```mermaid
flowchart TD
    A[ESP32] --> B[FreeRTOS Kernel]
    B --> C[Task Scheduler]

    C --> D[Sensor Task - Priority 3]
    C --> E[LED Task - Priority 2]
    C --> F[Serial Task - Priority 1]

    D -->|500 ms| G[MPU6050]
    E -->|500 ms| H[LED GPIO 2]
    F -->|2000 ms| I[Serial Monitor]

    D --> J[Sensor Queue]
    J --> F

    E --> K[LED Queue]
    K --> F
```

## Task Description

| Task | Priority | Execution Period | Function |
|---|---:|---:|---|
| Sensor Task | 3 | 500 ms | Reads MPU6050 acceleration |
| LED Task | 2 | 500 ms | Toggles onboard LED |
| Serial Task | 1 | 2000 ms | Reports sensor and timing data |

## FreeRTOS Concepts Implemented

- Task creation and scheduling
- Task priorities
- Periodic task execution using `vTaskDelayUntil()`
- Inter-task communication using FreeRTOS queues
- Queue overwrite and peek operations
- Task execution period measurement

## Timing Results

| Task | Expected Period | Observed Period |
|---|---:|---:|
| Sensor Task | 500 ms | 500 ms |
| LED Task | 500 ms | 500 ms |
| Serial Task | 2000 ms | 2000 ms |

Actual measurements should be verified using the Serial Monitor output.

## Development Environment

- Arduino IDE
- ESP32
- FreeRTOS
- MPU6050
- C/C++