#include "kernel/types.h"
#include "user/user.h"

int is_valid_count(char *s){
  // First argument must be a single digit between 1 and 5
  if (strlen(s) != 1)
    return 0;

  if (s[0] < '1' || s[0] > '5')
    return 0;

  return 1;
}

int main(int argc, char *argv[]){
  if (argc != 2) {
    printf("Valid command format: pstest <n>\n");
    exit(1);
  }

  if (!is_valid_count(argv[1])) {
    printf("Error: Number of children must be between 1 and 5.\n");
    exit(1);
  }


  int n = atoi(argv[1]);
  printf("Creating %d child processes...\n", n);

  int created_children = 0;

  for (int i = 0; i < n; i++) {
    int pid = fork();
    if (pid < 0) {
      printf("Error: fork failed.\n");
      break;
    } else if (pid == 0) {
      printf("Child created. PID: %d\n", getpid());
      sleep(200);
      exit(0);
    } else {
      created_children++;
    }
  }

  for (int i = 0; i < created_children; i++) {
    wait(0);
  }

  printf("All child processes have terminated.\n");
  exit(0);
}