/* Implement ls -l | wc -l using fork(), pipe() and exec() */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int fd[2]; if (pipe(fd) == -1) { perror("pipe"); return 1; }
    pid_t p = fork(); if (p < 0) { perror("fork"); return 1; }
    if (p == 0) {
        close(fd[0]); dup2(fd[1], STDOUT_FILENO); close(fd[1]);
        execlp("ls", "ls", "-l", (char *)NULL); perror("execlp ls"); _exit(127);
    }
    pid_t q = fork(); if (q < 0) { perror("fork"); return 1; }
    if (q == 0) {
        close(fd[1]); dup2(fd[0], STDIN_FILENO); close(fd[0]);
        execlp("wc", "wc", "-l", (char *)NULL); perror("execlp wc"); _exit(127);
    }
    close(fd[0]); close(fd[1]); waitpid(p, NULL, 0); waitpid(q, NULL, 0);
    return 0;
}
