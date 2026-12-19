#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int pid = 0;
  int digit;

  if(argc != 2){
    printf("Usage: psinfo <pid>\n");
    exit(1);
  }

  for(int i = 0; argv[1][i] != '\0'; i++){
    if(argv[1][i] < '0' || argv[1][i] > '9'){
      printf("Error: Invalid PID.\n");
      exit(1);
    }

    digit = argv[1][i] - '0';

    if(pid > (2147483647 - digit) / 10){
      printf("Error: Invalid PID.\n");
      exit(1);
    }

    pid = pid * 10 + digit;
  }

  if(pid <= 0){
    printf("Error: Invalid PID.\n");
    exit(1);
  }

  if(psinfo(pid) == -1){
    printf("Error: Process not found.\n");
    exit(1);
  }

  exit(0);
}
