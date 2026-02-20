# V-DAQ Telemetry Aggregator Simulation

## Overview

This project implements a deterministic multi-source telemetry aggregator 
using Zephyr RTOS on QEMU x86.

## High-Level Architecture Design

The architecture is divided into three logical layers:

1. Data Producers
   - Uptime Producer (1 Hz)
   - Synthetic Sensor Producer (20 Hz)
   - Spike Generator (irregular bursts)

2. Overload Simulation
   - Background Load Thread
   - Periodically consumes CPU cycles
   - Simulates scheduling pressure
   - Used to validate determinism under load

3. Aggregation Layer
   - Aggregator Thread (5 Hz fixed frame rate)
   - Collects producer data
   - Detects deadline misses
   - Marks degraded frames when required

4. Output Layer
   - Logger Thread
   - Responsible for console I/O only
   - Isolates slow I/O from real-time aggregation

## Thread Model and Priority Rationale

The system uses six threads:

- Aggregator (highest priority)
- Uptime Producer
- Sensor Producer
- Spike Generator
- Logger
- Background Load Thread

Priority rationale:

The Aggregator has the highest priority to ensure deterministic
200 ms frame generation.

Producers have medium priority to ensure timely data availability.

Logger runs at lower priority to prevent console I/O
from affecting real-time scheduling.

The Load Thread simulates scheduling pressure and runs
at medium priority to introduce realistic contention.

## Data Ownership Model

All inter-thread communication is performed using bounded Zephyr message queues.

Each producer owns the data it generates until it is
successfully enqueued.

The Aggregator drains queues non-blocking and maintains
its own local copy of the latest values.

No shared mutable global state is used for system coordination.

## Backpressure and Overload Handling

All message queues are bounded.

Producers use non-blocking enqueue (K_NO_WAIT).
If a queue is full, messages are dropped.

The Aggregator detects deadline misses based on
absolute time scheduling and marks frames as degraded.

The Logger thread may also drop frames if frame_q is full,
ensuring memory usage remains bounded.

The system never blocks indefinitely under overload.


## Known Limitations and Trade-offs

- Timing precision is limited by Zephyr scheduling
  and QEMU execution jitter.

- Console output (printk) introduces additional latency.

- Sensor model is constrained to non-negative values
  to align with the unsigned average field defined in the specification.

- No hardware timers are used since the system runs
  entirely in a virtual environment.

## Sensor Sampling Mode

  The build-time macro `SENSOR_SMOOTH` selects the sensor model.

  When enabled:
  - A mean-target smoothing model is used (temperature-like behavior).

  When disabled:
  - A simple random-walk model is used (more dynamic variation).

  This allows controlled comparison between stable and highly dynamic input conditions.

## Build & Run

 - west build -b qemu_x86
 - west build -t run
 