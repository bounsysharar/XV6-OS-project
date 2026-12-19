#include "types.h"
#include "defs.h"
#include "param.h"
#include "x86.h"
#include "spinlock.h"
#include "rwlock.h"

struct rwlock global_rwlock;

void
init_global_rwlock(void)
{
  initrwlock(&global_rwlock);
}

void
initrwlock(struct rwlock *rw)
{
  initlock(&rw->lock, "rwlock");

  rw->readcount = 0;
  rw->writer_present = 0;
  rw->writers_waiting = 0;

  rw->reader_chan = &rw->reader_chan;
  rw->writer_chan = &rw->writer_chan;
}

void
readLock(struct rwlock *rw)
{
  acquire(&rw->lock);
  while(rw->writer_present > 0 || rw->writers_waiting > 0){
    sleep(rw->reader_chan, &rw->lock);
  }
  rw->readcount++;
  release(&rw->lock);
}

void
readUnlock(struct rwlock *rw)
{
  acquire(&rw->lock);
  rw->readcount--;
  if(rw->readcount == 0)
    wakeup(rw->writer_chan);
  release(&rw->lock);
}

void
writeLock(struct rwlock *rw)
{
  acquire(&rw->lock);
  rw->writers_waiting++;
  while(rw->readcount > 0 || rw->writer_present){
    sleep(rw->writer_chan, &rw->lock);
  }
  rw->writers_waiting--;
  rw->writer_present = 1;
  release(&rw->lock);
}

void
writeUnlock(struct rwlock *rw)
{
  acquire(&rw->lock);
  rw->writer_present = 0;

  if(rw->writers_waiting == 0){
    wakeup(rw->reader_chan);
  } else {
    wakeup(rw->writer_chan);
  }
  release(&rw->lock);
}
