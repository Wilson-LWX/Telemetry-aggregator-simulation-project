#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "app_threads.h"
#include "app_queues.h"

#define FRAME_PERIOD_MS           200
#define DEADLINE_TOLERANCE_MS     20     //could not be smaller than 10ms due to QEMU_X86 jitter
#define UPTIME_STALE_MS   (FRAME_PERIOD_MS * 5 + 200)   /* 5 frames + margin */

/*
 * Aggregator Thread
 *
 * Runs at a fixed 200 ms period (5 Hz) using absolute time scheduling.
 * Collects latest data from producer queues and builds telemetry frames.
 *
 * Responsibilities:
 *   - Maintain deterministic frame timing (no drift)
 *   - Detect deadline miss (lateness > tolerance)
 *   - Compute sensor average over last window
 *   - Mark degraded when required data is missing
 *   - Publish frames to logger via frame_q (non-blocking)
 */
void aggregator_thread(void *arg1, void *arg2, void *arg3)
{
    printk("aggregator thread started\n");

    uint32_t frame_id = 0;
    uint32_t missed_deadlines = 0;

    uint32_t last_uptime = 0;
    int64_t last_uptime_ts = -1;   /* ms, -1 means never received */

    int last_sensor = 0;
    bool have_sensor = false;

    bool degraded = false;

    int64_t expected = k_uptime_get();

    while (1)
    {
        expected += FRAME_PERIOD_MS;

        /* Sleep until expected time (absolute schedule, no drift) */
        int64_t now = k_uptime_get();
        int64_t sleep_ms = expected - now;
        if (sleep_ms > 0) 
        {
            k_sleep(K_MSEC((int32_t)sleep_ms));
        }

        now = k_uptime_get();
        int64_t lateness = now - expected;

        if (lateness > DEADLINE_TOLERANCE_MS)
        {
            missed_deadlines++;
            degraded = true;
            printk("[WARNING] deadline miss #%u: lateness=%lldms\n",
                   missed_deadlines, lateness);

            /* Catch up if we're more than one period late */
            while (now - expected > FRAME_PERIOD_MS) 
            {
                expected += FRAME_PERIOD_MS;
                missed_deadlines++;
                /* 
                  This is a serious problem so outputing ERROR message
                  Need further check and investigation to see why frame lost happened
                  In a production system, this would typically trigger enhanced diagnostics

                  Optional: __ASSERT(false, "missed multiple periods");
                */
                printk("[ERROR] additional missed frame, total=%u\n",
                       missed_deadlines);
            }
        }

        degraded = false;

        /* Drain uptime queue (latest only) */
        uptime_msg_t um;
        while (k_msgq_get(&uptime_q, &um, K_NO_WAIT) == 0)
        {
            last_uptime = um.uptime_sec;
            last_uptime_ts = um.timestamp_ms;
        }

        /* Drain sensor queue (avg over samples since last frame) */
        sensor_msg_t sm;
        uint32_t sum = 0;
        uint32_t cnt = 0;
        have_sensor = false;

        while (k_msgq_get(&sensor_q, &sm, K_NO_WAIT) == 0) 
        {
            last_sensor = sm.value;   //Sensor model guarantees non-negative values
            have_sensor = true;
            sum += sm.value;
            cnt++;
        }

        //printk("sum:%d count:%u\n", sum, cnt);

        uint32_t avg = 0;
        if (cnt > 0) 
        {
            avg = sum / (int32_t)cnt;
        }
        else
        {
            degraded = true;
        }

        //printk("now:%lld  last_uptime_ts:%lld\n", now, last_uptime_ts);
        
        if (last_uptime_ts < 0 || (now - last_uptime_ts) > UPTIME_STALE_MS)
        {
            degraded = true;

            printk("[WARNING] uptime stale: age=%lldms\n", now - last_uptime_ts);
        }
        
        if (!have_sensor)
        {
            degraded = true;   /* no sensor sample in this frame */

            printk("[WARNING] sensor data not received within frame\n");
        }

        /* IMPORTANT: if avg can be negative, make frame field int */
        telemetry_frame_t frame = 
        {
            .frame_id              = ++frame_id,
            .timestamp_ms          = now,
            .uptime_sec            = last_uptime,
            .latest_sensor_value   = last_sensor,
            .sensor_avg_last_200ms = avg,
            .degraded              = degraded,
        };

        if (k_msgq_put(&frame_q, &frame, K_NO_WAIT) != 0) 
        {
            printk("[WARNING] aggregator frame drop\n");
        }
    }
}
