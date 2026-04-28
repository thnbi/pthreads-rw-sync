#include "logger.h"

#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <time.h>

static pthread_mutex_t log_mutex = PTHREAD_MUTEX_INITIALIZER;
static struct timespec log_start;

static double elapsed_seconds(void) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    double s = (double)(now.tv_sec - log_start.tv_sec);
    s += (double)(now.tv_nsec - log_start.tv_nsec) / 1e9;
    return s;
}

void logger_init(void) {
    clock_gettime(CLOCK_MONOTONIC, &log_start);
}

void logger_log(const char *who, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    pthread_mutex_lock(&log_mutex);
    printf("[%7.3fs] [%-10s] ", elapsed_seconds(), who);
    vprintf(fmt, ap);
    printf("\n");
    fflush(stdout);
    pthread_mutex_unlock(&log_mutex);
    va_end(ap);
}

void logger_destroy(void) {
    pthread_mutex_destroy(&log_mutex);
}
