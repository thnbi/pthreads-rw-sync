#ifndef READER_H
#define READER_H

#include "rwlock.h"
#include "shared.h"

typedef struct {
    int id;
    int iterations;
    rwlock *lock;
    shared_resource *resource;
} reader_args;

void *reader_run(void *arg);

#endif
