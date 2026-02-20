#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "app_threads.h"
#include "app_queues.h"

/*
 * Logger Thread
 *
 * Blocks on frame_q(K_FOREVER) and prints frames.
 * Keeps console I/O out of the aggregator to reduce timing jitter.
 */
void logger_thread(void *arg1, void *arg2, void *arg3)
{
    printk("logger thread started\n");

    telemetry_frame_t f;

    while (1) 
    {
        k_msgq_get(&frame_q, &f, K_FOREVER);

        printk("FRAME %u| ts=%lld| up=%u| sensor=%d| avg=%u| degraded=%d\n",
               f.frame_id, f.timestamp_ms, f.uptime_sec,
               f.latest_sensor_value, f.sensor_avg_last_200ms,
               f.degraded ? 1 : 0);
    }
}
