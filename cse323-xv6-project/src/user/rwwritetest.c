#include "types.h"
#include "stat.h"
#include "user.h"

int
main(void)
{
    int pid1, pid2;
    pid1 = fork();
    if(pid1 < 0){
        printf(1, "fork failed\n");
        exit();
    }
    if(pid1 == 0){
        int acquired, released;
        printf(1,
               "Time : [%d] [Reader 1] Acquiring read lock...\n", uptime());
        rwlock_read_lock();
        acquired = uptime();
        printf(1,
               "Time : [%d] [Reader 1] Acquired read lock.\n", acquired);
        sleep(50);
        released = uptime();
        printf(1,
               "Time : [%d] [Reader 1] Releasing read lock.\n",
               released);
        rwlock_read_unlock();
        exit();
    }
    sleep(10);
    pid2 = fork();
    if(pid2 < 0){
        printf(1, "fork failed\n");
        exit();
    }
    if(pid2 == 0){
        printf(1,
               "Time : [%d] [Writer 1] Trying to acquire write lock...\n",
               uptime());
        rwlock_write_lock();
        printf(1,
               "Time: [%d] [Writer 1] SUCCESS! Writer 1 acquired the lock.\n",
               uptime());
        sleep(20);
        printf(1,
               "Time: [%d] [Writer 1] Releasing write lock.\n",
               uptime());
        rwlock_write_unlock();
        exit();
    }

    sleep(10);

    printf(1,
           "Time : [%d] [Reader 2] Trying to acquire read lock while Writer 1 is waiting...\n",
           uptime());
    printf(1,
           "Time : [%d] [Reader 2] I should BLOCK because Writer 1 has priority.\n",
           uptime());
    rwlock_read_lock();
    printf(1,
           "Time : [%d] [Reader 2] SUCCESS! Reader 2 acquired the lock.\n",
           uptime());
    sleep(20);
    printf(1,
           "Time : [%d] [Reader 2] Releasing read lock.\n",
           uptime());
    rwlock_read_unlock();
    wait();
    wait();
    printf(1, "Test complete\n");
    exit();
}
