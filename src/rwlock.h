#ifndef RWLOCK_H
#define RWLOCK_H

typedef struct rwlock rwlock;

typedef struct {
    int reader_count;
    int first_reader;
} rwlock_enter;

typedef struct {
    int reader_count;
    int last_reader;
} rwlock_leave;

rwlock *rwlock_create(void);
void    rwlock_destroy(rwlock *l);

rwlock_enter rwlock_read_acquire(rwlock *l);
rwlock_leave rwlock_read_release(rwlock *l);

void rwlock_write_acquire(rwlock *l);
void rwlock_write_release(rwlock *l);

#endif
