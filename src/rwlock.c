#include "rwlock.h"

#include <pthread.h>
#include <semaphore.h>
#include <stdlib.h>

struct rwlock {
    int reader_count;
    pthread_mutex_t counter_mutex;
    sem_t resource_sem;
};

rwlock *rwlock_create(void) {
    rwlock *l = malloc(sizeof *l);
    if (l == NULL) return NULL;
    l->reader_count = 0;
    pthread_mutex_init(&l->counter_mutex, NULL);
    sem_init(&l->resource_sem, 0, 1);
    return l;
}

void rwlock_destroy(rwlock *l) {
    pthread_mutex_destroy(&l->counter_mutex);
    sem_destroy(&l->resource_sem);
    free(l);
}

rwlock_enter rwlock_read_acquire(rwlock *l) {
    rwlock_enter e = {0, 0};
    pthread_mutex_lock(&l->counter_mutex);
    l->reader_count++;
    e.first_reader = (l->reader_count == 1);
    if (e.first_reader) {
        sem_wait(&l->resource_sem);
    }
    e.reader_count = l->reader_count;
    pthread_mutex_unlock(&l->counter_mutex);
    return e;
}

rwlock_leave rwlock_read_release(rwlock *l) {
    rwlock_leave x = {0, 0};
    pthread_mutex_lock(&l->counter_mutex);
    l->reader_count--;
    x.reader_count = l->reader_count;
    x.last_reader = (l->reader_count == 0);
    if (x.last_reader) {
        sem_post(&l->resource_sem);
    }
    pthread_mutex_unlock(&l->counter_mutex);
    return x;
}

void rwlock_write_acquire(rwlock *l) {
    sem_wait(&l->resource_sem);
}

void rwlock_write_release(rwlock *l) {
    sem_post(&l->resource_sem);
}
