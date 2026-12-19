#include "types.h"
#include "stat.h"
#include "user.h"

void
reader(void)
{
    printf(1, "[%d] Reader %d: trying to acquire read lock\n", uptime(), getpid());
    rwlock_read_lock();
    printf(1, "[%d] Reader %d: acquired read lock\n", uptime(), getpid());
    sleep(100);
    printf(1, "[%d] Reader %d: releasing read lock\n", uptime(), getpid());
    rwlock_read_unlock();
    exit();
}
int
main(void)
{
    int pid1, pid2, pid3;
    pid1 = fork();
    if(pid1 == 0)
        reader();
    pid2 = fork();
    if(pid2 == 0)
        reader();
    pid3 = fork();
    if(pid3 == 0)
        reader();
    wait();
    wait();
    wait();
    printf(1, "All readers finished\n");
    exit();
}
