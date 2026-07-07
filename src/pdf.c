#include "pdf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int count_pages(char *fileName) {
  int pages = 0;
  int fd[2];

  if (pipe(fd) == -1) {
    perror("pipe failed");
    return -1;
  }

  pid_t id = fork();

  if (id < 0) {
    perror("fork failed");
    close(fd[0]);
    close(fd[1]);
    return -1;
  } else if (id == 0) { // child
    close(fd[0]);       // read end

    if (dup2(fd[1], STDOUT_FILENO) == -1) {
      perror("dup2 failed");
      exit(EXIT_FAILURE);
    }
    close(fd[1]);

    char *args[] = {"qpdf", "--show-npages", fileName, NULL};

    execvp("/usr/libexec/cups/filter/qpdf", args);

    perror("execvp failed"); // if execvp returns means an error occured
    exit(EXIT_FAILURE);
  } else {        // parent
    close(fd[1]); // write

    char buff[64];
    int bytes = read(fd[0], buff, sizeof(buff) - 1);
    if (bytes < 0) {
      perror("read failed");
      close(fd[0]);
      return -1;
    }

    buff[bytes] = '\0';
    close(fd[0]);

    int status;
    waitpid(id, &status, 0);

    if (WIFEXITED(status)) {
      fprintf(stderr, "qpdf finished with exit code: %d\n",
              WEXITSTATUS(status));
    }

    pages = atoi(buff);
  }

  return pages;
}
