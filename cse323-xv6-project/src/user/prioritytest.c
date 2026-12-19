#include "types.h"
#include "stat.h"
#include "user.h"

void
busy_work(void)
{
  volatile int i;
  volatile int j;

  for(i = 0; i < 100000; i++){
    for(j = 0; j < 100; j++){
      ;
    }
  }
}

void
run_process(int priority)
{
  int i;

  set_priority(priority);

  for(i = 0; i < 100; i++){
    busy_work();
  }

  exit();
}

int
main(void)
{
  int pid;

  pid = fork();
  if(pid == 0)
    run_process(15);

  pid = fork();
  if(pid == 0)
    run_process(15);

  pid = fork();
  if(pid == 0)
    run_process(2);

  wait();
  wait();
  wait();

  printf(1, "TEST COMPLETE\n");

  exit();
}
