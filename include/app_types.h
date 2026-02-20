#ifndef APP_TYPES_H
#define APP_TYPES_H

#include <zephyr/kernel.h>
#include <stdbool.h>
#include <stdint.h>

/* Producer messages */
typedef struct uptime_msg{
    uint32_t uptime_sec;
    int64_t  timestamp_ms;
} uptime_msg_t;

typedef struct sensor_msg{
    int      value;
    int64_t  timestamp_ms;
} sensor_msg_t;

typedef struct spike_msg{
    uint32_t spike_count;
    int64_t  timestamp_ms;
} spike_msg_t;

/* Telemetry frame */
typedef struct telemetry_frame{
    uint32_t frame_id;
    int64_t  timestamp_ms;
    uint32_t uptime_sec;
    int      latest_sensor_value;
    uint32_t sensor_avg_last_200ms;
    bool     degraded;
} telemetry_frame_t;

#endif
