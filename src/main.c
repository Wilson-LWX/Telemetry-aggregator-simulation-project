#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "app_types.h"
#include "app_threads.h"

/* Queue sizes */
#define UPTIME_QUE_SIZE   4
#define SENSOR_QUE_SIZE   16
#define SPIKE_QUE_SIZE    8
#define FRAME_QUE_SIZE    8

/* Message Queues */
K_MSGQ_DEFINE(uptime_q, sizeof(uptime_msg_t), UPTIME_QUE_SIZE, 4);
K_MSGQ_DEFINE(sensor_q, sizeof(sensor_msg_t), SENSOR_QUE_SIZE, 4);
K_MSGQ_DEFINE(spike_q, sizeof(spike_msg_t), SPIKE_QUE_SIZE, 4);
K_MSGQ_DEFINE(frame_q, sizeof(telemetry_frame_t), FRAME_QUE_SIZE, 4);

/* Thread stacks */
#define DEFAULT_STACK_SZ 1024   //default stack size for common usage

K_THREAD_STACK_DEFINE(uptime_stack, DEFAULT_STACK_SZ);
K_THREAD_STACK_DEFINE(sensor_stack, DEFAULT_STACK_SZ);
K_THREAD_STACK_DEFINE(spike_stack,  DEFAULT_STACK_SZ);
K_THREAD_STACK_DEFINE(load_stack,   DEFAULT_STACK_SZ);
K_THREAD_STACK_DEFINE(agg_stack,    DEFAULT_STACK_SZ);
K_THREAD_STACK_DEFINE(logger_stack, DEFAULT_STACK_SZ);

/* Thread control blocks */
static struct k_thread uptime_tcb;
static struct k_thread sensor_tcb;
static struct k_thread spike_tcb;
static struct k_thread load_tcb;
static struct k_thread agg_tcb;
static struct k_thread logger_tcb;

/* Priorities (smaller number = higher priority) */
#define PRIO_AGG    2
#define PRIO_SENSOR 4
#define PRIO_SPIKE  5
#define PRIO_UPTIME 6
#define PRIO_LOAD   7
#define PRIO_LOGGER 8

int main(void)
{
    printk("Telemetry Aggregator Booting...\n");

    k_thread_create(&agg_tcb, agg_stack, DEFAULT_STACK_SZ,
                    aggregator_thread, NULL, NULL, NULL,
                    PRIO_AGG, 0, K_NO_WAIT);

    k_thread_create(&sensor_tcb, sensor_stack, DEFAULT_STACK_SZ,
                    sensor_thread, NULL, NULL, NULL,
                    PRIO_SENSOR, 0, K_NO_WAIT);

    k_thread_create(&spike_tcb, spike_stack, DEFAULT_STACK_SZ,
                    spike_thread, NULL, NULL, NULL,
                    PRIO_SPIKE, 0, K_NO_WAIT);

    k_thread_create(&uptime_tcb, uptime_stack, DEFAULT_STACK_SZ,
                    uptime_thread, NULL, NULL, NULL,
                    PRIO_UPTIME, 0, K_NO_WAIT);

    k_thread_create(&logger_tcb, logger_stack, DEFAULT_STACK_SZ,
                    logger_thread, NULL, NULL, NULL,
                    PRIO_LOGGER, 0, K_NO_WAIT);

    k_thread_create(&load_tcb, load_stack, DEFAULT_STACK_SZ,
                    load_thread, NULL, NULL, NULL,
                    PRIO_LOAD, 0, K_NO_WAIT);   

    return 0;
}