#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/random/random.h>
#include "app_threads.h"
#include "app_queues.h"

/*
 * Spike Generator Thread
 *
 * Produces random burst events to simulate irregular system activity.
 * Runs with randomized sleep interval (50–500 ms).
 * Non-blocking publish to spike_q.
 * Spike events are best-effort,drops are acceptable and not logged.
 */
void spike_thread(void *arg1, void *arg2, void *arg3)
{        
    printk("spike thread started\n");

    uint32_t count = 0;

    while (1) 
    {
        /* random sleep 50~500ms */
        uint32_t sleep_ms = 50 + (sys_rand32_get() % 451);
        k_sleep(K_MSEC(sleep_ms));

        spike_msg_t msg = 
        {
            .spike_count  = ++count,
            .timestamp_ms = k_uptime_get(),
        };

        (void)k_msgq_put(&spike_q, &msg, K_NO_WAIT);
    }
}
