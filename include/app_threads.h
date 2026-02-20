#ifndef APP_THREADS_H
#define APP_THREADS_H

void uptime_thread(void *, void *, void *);
void sensor_thread(void *, void *, void *);
void spike_thread(void *, void *, void *);
void load_thread(void *, void *, void *);
void aggregator_thread(void *, void *, void *);
void logger_thread(void *, void *, void *);

#endif
