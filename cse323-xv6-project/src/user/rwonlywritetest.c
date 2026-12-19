#include "types.h"
#include "stat.h"
#include "user.h"

int
main(void)
{
  int pid1;
  pid1 = fork();
  if(pid1 == 0){
    printf(1, "[%d] [Writer 1] Acquiring the lock...\n", uptime());
    rwlock_write_lock();
    printf(1, "[%d] [Writer 1] Acquired the lock.\n", uptime());
    sleep(50);
    printf(1, "[%d] [Writer 1] Releasing the lock NOW.\n", uptime());
    rwlock_write_unlock();
    exit();
  }
  else {
    sleep(10);
    printf(1, "[%d] [Writer 2] Trying to acquire the lock while Writer 1 is holding it...\n", uptime());
    rwlock_write_lock();
    printf(1, "[%d] [Writer 2] Acquired the lock.\n", uptime());
    rwlock_write_unlock();
    wait();
    exit();
  }
}
