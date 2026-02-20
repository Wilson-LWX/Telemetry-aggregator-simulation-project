#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/random/random.h>
#include "app_threads.h"
#include "app_queues.h"

//set sensor measurement constraints
#define SENSOR_MEAS_MIN  0    //Non-negative domain to match unsigned avg field in telemetry_frame
#define SENSOR_MEAS_MAX  100
#define SENSOR_TARGET  25

#define SENSOR_SMOOTH    //for smoother sensor samping algorithm

/*
 * Synthetic Sensor Producer Thread
 *
 * Runs at 20 Hz (50 ms period).
 * Generates bounded synthetic numeric values using a random walk model.
 * Publishes timestamped samples to sensor_q.
 * Non-blocking.
 * Drops samples if queue is full.
 *
 * Aggregator computes average over 200 ms windows.
 */
void sensor_thread(void *arg1, void *arg2, void *arg3)
{
    printk("sensor thread started\n");

    int value = SENSOR_TARGET;   //measurement base
    static uint32_t drop_cnt = 0;

    while (1) 
    {                    
        #ifdef SENSOR_SMOOTH
            /* generate target around 25 (+/-5 noise) */
            int noise = (int)(sys_rand32_get() % 11) - 5;
            int target = SENSOR_TARGET + noise;

            /* smooth toward target (low-pass behavior) */
            value = (value * 7 + target * 3) / 10;

            //printk("value:%d target:%d\n", value, target);
        #else
            int step = (int)(sys_rand32_get() % 11) - 5;  /* bounded random walk: -5 ... +5 */
            value += step;

            //printk("value:%d step:%d\n", value, step);
        #endif

        if (value < SENSOR_MEAS_MIN) value = SENSOR_MEAS_MIN;
        if (value > SENSOR_MEAS_MAX) value = SENSOR_MEAS_MAX;

        sensor_msg_t msg = 
        {
            .value        = value,
            .timestamp_ms = k_uptime_get(),
        };

        int ret = k_msgq_put(&sensor_q, &msg, K_NO_WAIT);
        if (ret != 0) 
        {
            drop_cnt ++;
            printk("[WARNING] sensor thread msg drop count:%u\n", drop_cnt);
        }

        k_sleep(K_MSEC(50));
    }
}
