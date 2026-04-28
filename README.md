# threads_sync

Classic readers/writers synchronization in C using POSIX threads and a binary semaphore.

Multiple reader threads and one writer thread share an integer resource. Readers access it concurrently. The writer holds exclusive access. Readers block the writer while any reader is active, and the writer blocks all readers while writing.

## Build and run

```bash
make          # builds ./threads_sync
make run      # builds and runs
make clean    # removes build/ and the binary
```

Toolchain: `gcc -pthread`, `-std=gnu11`.

## Synchronization

Two primitives, both in `src/rwlock.{c,h}`:

* `pthread_mutex_t counter_mutex` protects `reader_count`, the number of active readers.
* `sem_t resource_sem` (binary semaphore, initial value 1) protects the shared resource.

The first reader to enter does `sem_wait` on `resource_sem`, blocking the writer. Subsequent readers only bump the counter under `counter_mutex` and proceed. The last reader to leave does `sem_post`, releasing the writer. The writer does `sem_wait` before writing and `sem_post` after.

A semaphore is used instead of a second mutex because acquire and release of `resource_sem` happen on different threads (first reader in, last reader out). `pthread_mutex_t` in NORMAL mode has undefined behavior when unlocked by a thread that did not lock it; POSIX semaphores have no ownership concept.

This is the readers preference variant: continuous reader arrivals can starve the writer.

## Layout

```
src/
  main.c        spawns and joins threads
  rwlock.{c,h}  reader/writer lock (counter_mutex + resource_sem)
  reader.{c,h}  reader thread loop
  writer.{c,h}  writer thread loop
  shared.{c,h}  protected int resource
  logger.{c,h}  thread-safe logging with monotonic timestamps
Makefile
```

`main.c` spawns 4 readers (5 iterations each) and 1 writer (4 iterations), joins them, then tears down the lock, resource, and logger.

## Log output

Each line is `timestamp thread_id message`. Events emitted:

* `requesting read access`, `requesting write access`
* `entered read region (N active)`, `left read region (N active)`
* `first reader blocking writer`, `last reader releasing writer`
* `entered critical region`, `left critical region`
* `read value=X`, `wrote value=X`
* `all threads finished, shutting down`
