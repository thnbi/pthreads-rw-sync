#include "writer.h"

#include "logger.h"

#include <stdio.h>
#include <unistd.h>

static void make_label(char *out, size_t n, int id) {
    snprintf(out, n, "writer-%d", id);
}

static void simulate_write_work(void) {
    usleep(200 * 1000);
}

static void simulate_idle(void) {
    usleep(300 * 1000);
}

void *writer_run(void *arg) {
    writer_args *a = arg;
    char who[16];
    make_label(who, sizeof who, a->id);
    int next = 100 * a->id;

    for (int i = 0; i < a->iterations; i++) {
        logger_log(who, "requesting write access");

        rwlock_write_acquire(a->lock);
        logger_log(who, "entered critical region");

        shared_write(a->resource, next);
        logger_log(who, "wrote value=%d", next);
        simulate_write_work();

        rwlock_write_release(a->lock);
        logger_log(who, "left critical region");

        next++;
        simulate_idle();
    }
    return NULL;
}
