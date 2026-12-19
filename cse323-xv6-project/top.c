#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
  int i;
  int refresh = 2;

  (void)argc;
  (void)argv;

  for(i = 0; i < 20; i++){
    cps(1);
    sleep(refresh);
    printf(1, "\n--- refresh %d ---\n", i+1);
  }

  printf(1, "top: done\n");
  exit();
}
