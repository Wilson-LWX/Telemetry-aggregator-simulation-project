#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "app_threads.h"
#include "app_queues.h"

/*
 * Uptime Producer Thread
 *
 * Runs at 1 Hz.
 * Retrieves system uptime from Zephyr kernel.
 * Publishes timestamped uptime message to uptime_q.
 * Non-blocking.
 * Drops on full queue.
 */
void uptime_thread(void *arg1, void *arg2, void *arg3)
{
    printk("uptime thread started\n");

    static uint32_t drop_cnt = 0;

    while (1) 
    {
        int64_t now = k_uptime_get();
        uptime_msg_t msg = 
        {
            .timestamp_ms = now,
            .uptime_sec   = (uint32_t)(now / 1000),
        };

        int ret = k_msgq_put(&uptime_q, &msg, K_NO_WAIT);
        if (ret != 0) 
        {
            drop_cnt ++;
            /* discard msg due to full queue */
            printk("[WARNING] uptime thread msg drop count:%u\n", drop_cnt);
        }

        k_sleep(K_SECONDS(1));
    }
}
