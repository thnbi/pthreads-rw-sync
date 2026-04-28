#include "logger.h"
#include "reader.h"
#include "rwlock.h"
#include "shared.h"
#include "writer.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_READERS   4
#define NUM_WRITERS   1
#define READER_ITERS  5
#define WRITER_ITERS  4

static void spawn_readers(pthread_t *threads, reader_args *args, int n,
                          rwlock *lock, shared_resource *resource) {
    for (int i = 0; i < n; i++) {
        args[i] = (reader_args){
            .id = i + 1,
            .iterations = READER_ITERS,
            .lock = lock,
            .resource = resource,
        };
        pthread_create(&threads[i], NULL, reader_run, &args[i]);
    }
}

static void spawn_writers(pthread_t *threads, writer_args *args, int n,
                          rwlock *lock, shared_resource *resource) {
    for (int i = 0; i < n; i++) {
        args[i] = (writer_args){
            .id = i + 1,
            .iterations = WRITER_ITERS,
            .lock = lock,
            .resource = resource,
        };
        pthread_create(&threads[i], NULL, writer_run, &args[i]);
    }
}

static void join_all(pthread_t *threads, int n) {
    for (int i = 0; i < n; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(void) {
    logger_init();
    logger_log("main", "starting %d readers and %d writers", NUM_READERS, NUM_WRITERS);

    rwlock *lock = rwlock_create();
    shared_resource *resource = shared_create(0);

    pthread_t reader_threads[NUM_READERS];
    reader_args reader_a[NUM_READERS];
    pthread_t writer_threads[NUM_WRITERS];
    writer_args writer_a[NUM_WRITERS];

    spawn_readers(reader_threads, reader_a, NUM_READERS, lock, resource);
    spawn_writers(writer_threads, writer_a, NUM_WRITERS, lock, resource);

    join_all(reader_threads, NUM_READERS);
    join_all(writer_threads, NUM_WRITERS);

    logger_log("main", "all threads finished, shutting down");

    shared_destroy(resource);
    rwlock_destroy(lock);
    logger_destroy();
    return EXIT_SUCCESS;
}
