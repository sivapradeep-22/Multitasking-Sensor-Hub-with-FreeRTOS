# ESP32 FreeRTOS – Week 1

## Project Overview
A real-time multitasking implementation using ESP32, FreeRTOS and an MPU6050 accelerometer.

## Hardware
- ESP32 Development Board
- MPU6050 Accelerometer
- LED
- 220Ω Resistor

## Pin Connections

| Component | ESP32 Pin |
|---|---|
| MPU6050 SDA | GPIO 21 |
| MPU6050 SCL | GPIO 22 |
| MPU6050 VCC | 3.3V |
| MPU6050 GND | GND |
| LED | GPIO 2 (Onboard) |

## FreeRTOS Tasks

| Task | Priority | Period | Function |
|---|---:|---:|---|
| Sensor Task | 3 | 500 ms | Reads acceleration |
| LED Task | 2 | 500 ms | Controls LED heartbeat |
| Serial Task | 1 | 2000 ms | Reports sensor data and timing |

## Concepts Implemented
- FreeRTOS task creation
- Task priorities
- Task scheduling
- vTaskDelayUntil()
- Inter-task communication using queues
- MPU6050 I2C communication
- Task-period measurement using esp_timer_get_time()

## Measured Results

| Task | Target Period | Measured Period |
|---|---:|---:|
| Sensor | 500 ms | 500 ms |
| LED | 500 ms | 500 ms |
| Serial | 2000 ms | 2000 ms |

## Development Environment
- ESP32 DevKit
- Arduino IDE
- FreeRTOS
- MPU6050
<<<<<<< HEAD

## Task Architecture

```mermaid
flowchart TD
=======
## Task Diagram
    flowchart TD
>>>>>>> b571925f922fc553ac29df76c5906be9e425d614
    A[ESP32] --> B[FreeRTOS Kernel]
    B --> C[Task Scheduler]

    C --> D[Sensor Task - Priority 3]
    C --> E[LED Task - Priority 2]
    C --> F[Serial Task - Priority 1]

    D -->|500 ms| G[MPU6050 Sensor]
    E -->|500 ms| H[LED GPIO 2]
    F -->|2000 ms| I[Serial Monitor]

    D --> J[Sensor Queue]
    J --> F

    E --> K[LED Queue]
    K --> F

