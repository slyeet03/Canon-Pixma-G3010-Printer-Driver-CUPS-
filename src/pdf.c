#include "pdf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int count_pages(char *fileName) {
  pid_t id = fork();

  if (id < 0) {
    perror("fork failed");
    exit(1);
  } else if (id == 0) { // child
    char *args[] = {"qpdf", "--show-npages", fileName, NULL};

    execvp("qpdf", args);

    perror("execvp failed"); // if execvp returns means an error occured
    exit(1);
  } else { // parent
    int status;
    waitpid(id, &status, 0);

    if (WIFEXITED(status)) {
      printf("qpdf finished with exit code: %d\n", WEXITSTATUS(status));
    }
  }

  return 0;
}

int main() {
  char fileName[50];

  write(1, "Enter file name: \n", sizeof("Enter file name: \n"));
  fgets(fileName, sizeof(fileName), stdin);
  fileName[strcspn(fileName, "\n")] = '\0';

  count_pages(fileName);

  return 0;
}
