#include "types.h"
#include "stat.h"
#include "user.h"

void
busy_work(void)
{
  volatile int i, j;
  for(i = 0; i < 50000; i++)
    for(j = 0; j < 50; j++)
      ;
}

int
main(void)
{
  int pid, prio;
  int i;

  printf(1, "Priority stress: spawning 6 processes at varying priorities\n");
  for(i = 0; i < 6; i++){
    pid = fork();
    if(pid == 0){
      prio = (i % 3) * 5 + 5;
      set_priority(prio);
      printf(1, "  [PID=%d] started with priority %d\n", getpid(), prio);
      for(int k = 0; k < 50; k++)
        busy_work();
      printf(1, "  [PID=%d] done\n", getpid());
      exit();
    }
  }
  for(i = 0; i < 6; i++)
    wait();
  printf(1, "Priority stress complete\n");
  exit();
}
