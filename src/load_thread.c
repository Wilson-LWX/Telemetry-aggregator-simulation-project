#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/random/random.h>
#include "app_threads.h"

#define LOAD_CYCLE_MS     100
#define LOAD_BUSY_MAX_MS   80

/*
 * Background Load Thread
 *
 * Periodically consumes CPU time to simulate scheduling pressure.
 * Each cycle consists of:
 *   - A random busy phase (0–80 ms) using k_busy_wait()
 *   - A sleep phase to complete a fixed 100 ms cycle
 *
 * This thread introduces intermittent CPU load to test:
 *   - Deterministic 200 ms frame generation
 *   - Deadline miss detection
 *   - System behavior under contention
 *
 * It does not interact with message queues.
 */
void load_thread(void *arg1, void *arg2, void *arg3)
{      
    printk("load thread started\n");

    while (1) 
    {
        uint32_t busy_ms = sys_rand32_get() % (LOAD_BUSY_MAX_MS + 1);
        k_busy_wait(busy_ms * 1000); /* us */

        k_sleep(K_MSEC(LOAD_CYCLE_MS - busy_ms));        
    }
}
