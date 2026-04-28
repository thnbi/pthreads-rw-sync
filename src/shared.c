#include "shared.h"

#include <stdlib.h>

struct shared_resource {
    int value;
};

shared_resource *shared_create(int initial) {
    shared_resource *r = malloc(sizeof *r);
    if (r == NULL) return NULL;
    r->value = initial;
    return r;
}

int shared_read(const shared_resource *r) {
    return r->value;
}

void shared_write(shared_resource *r, int value) {
    r->value = value;
}

void shared_destroy(shared_resource *r) {
    free(r);
}
