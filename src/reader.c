#include "reader.h"

#include "logger.h"

#include <stdio.h>
#include <unistd.h>

static void make_label(char *out, size_t n, int id) {
    snprintf(out, n, "reader-%d", id);
}

static void simulate_read_work(void) {
    usleep(150 * 1000);
}

static void simulate_idle(void) {
    usleep(120 * 1000);
}

void *reader_run(void *arg) {
    reader_args *a = arg;
    char who[16];
    make_label(who, sizeof who, a->id);

    for (int i = 0; i < a->iterations; i++) {
        logger_log(who, "requesting read access");

        rwlock_enter e = rwlock_read_acquire(a->lock);
        if (e.first_reader) {
            logger_log(who, "first reader blocking writer");
        }
        logger_log(who, "entered read region (%d active)", e.reader_count);

        int value = shared_read(a->resource);
        logger_log(who, "read value=%d", value);
        simulate_read_work();

        rwlock_leave x = rwlock_read_release(a->lock);
        logger_log(who, "left read region (%d active)", x.reader_count);
        if (x.last_reader) {
            logger_log(who, "last reader releasing writer");
        }

        simulate_idle();
    }
    return NULL;
}
