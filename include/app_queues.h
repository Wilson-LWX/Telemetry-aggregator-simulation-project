#ifndef APP_QUEUES_H
#define APP_QUEUES_H

#include <zephyr/kernel.h>
#include "app_types.h"

/* These are defined in main.c */
extern struct k_msgq uptime_q;
extern struct k_msgq sensor_q;
extern struct k_msgq spike_q;
extern struct k_msgq frame_q;

#endif
