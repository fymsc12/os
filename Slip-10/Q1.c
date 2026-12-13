/* Execute two commands connected by a pipe */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc < 3) { fprintf(stderr, "Usage: %s command1 command2\nExample: %s ls wc\n", argv[0], argv[0]); return 1; }
    int fd[2]; if (pipe(fd) == -1) { perror("pipe"); return 1; }
    pid_t p = fork(); if (p < 0) { perror("fork"); return 1; }
    if (p == 0) { close(fd[0]); dup2(fd[1], 1); close(fd[1]); execlp(argv[1], argv[1], (char *)NULL); perror("exec"); _exit(127); }
    pid_t q = fork(); if (q < 0) { perror("fork"); return 1; }
    if (q == 0) { close(fd[1]); dup2(fd[0], 0); close(fd[0]); execlp(argv[2], argv[2], (char *)NULL); perror("exec"); _exit(127); }
    close(fd[0]); close(fd[1]); waitpid(p, NULL, 0); waitpid(q, NULL, 0); return 0;
}
