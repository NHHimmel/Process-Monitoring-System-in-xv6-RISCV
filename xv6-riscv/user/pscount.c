#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc != 1){
    printf("Usage: pscount\n");
    exit(1);
  }
  printf("Total allocated processes: %d\n", pscount());
  exit(0);
}
