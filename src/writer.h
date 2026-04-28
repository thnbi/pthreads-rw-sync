#ifndef WRITER_H
#define WRITER_H

#include "rwlock.h"
#include "shared.h"

typedef struct {
    int id;
    int iterations;
    rwlock *lock;
    shared_resource *resource;
} writer_args;

void *writer_run(void *arg);

#endif
