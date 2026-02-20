cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV(ZEPHYR_BASE))
project(telemetry_aggregator)

target_sources(app PRIVATE 
  src/main.c
  src/uptime_thread.c
  src/sensor_thread.c
  src/spike_thread.c
  src/load_thread.c
  src/aggregator_thread.c
  src/logger_thread.c
)

target_include_directories(app PRIVATE include)
