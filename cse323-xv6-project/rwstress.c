#include "types.h"
#include "stat.h"
#include "user.h"

void
reader(int id)
{
  int i;
  for(i = 0; i < 3; i++){
    rwlock_read_lock();
    printf(1, "  [Reader %d] hold %d\n", id, i);
    sleep(5);
    rwlock_read_unlock();
  }
  exit();
}

void
writer(int id)
{
  int i;
  for(i = 0; i < 2; i++){
    rwlock_write_lock();
    printf(1, "  [Writer %d] hold %d\n", id, i);
    sleep(10);
    rwlock_write_unlock();
  }
  exit();
}

int
main(void)
{
  int i;
  printf(1, "RW stress: 3 readers + 2 writers\n");
  for(i = 0; i < 3; i++){
    if(fork() == 0) reader(i);
  }
  for(i = 0; i < 2; i++){
    if(fork() == 0) writer(i);
  }
  for(i = 0; i < 5; i++)
    wait();
  printf(1, "RW stress complete\n");
  exit();
}
