#ifndef RWLOCK_H
#define RWLOCK_H

#include "spinlock.h"

struct rwlock {
  struct spinlock lock;

  int readcount;
  int writer_present;
  int writers_waiting;

  void *reader_chan;
  void *writer_chan;
};

extern struct rwlock global_rwlock;

void init_global_rwlock(void);
void initrwlock(struct rwlock *rw);

void readLock(struct rwlock *rw);
void readUnlock(struct rwlock *rw);

void writeLock(struct rwlock *rw);
void writeUnlock(struct rwlock *rw);

#endif
