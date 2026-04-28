#ifndef SHARED_H
#define SHARED_H

typedef struct shared_resource shared_resource;

shared_resource *shared_create(int initial);
int  shared_read(const shared_resource *r);
void shared_write(shared_resource *r, int value);
void shared_destroy(shared_resource *r);

#endif
