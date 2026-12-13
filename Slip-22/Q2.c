/* Block Ctrl-C and Ctrl-\\ while executing ls -l | wc -l */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main(void) {
    sigset_t set, old;
    sigemptyset(&set); sigaddset(&set, SIGINT); sigaddset(&set, SIGQUIT);
    if (sigprocmask(SIG_BLOCK, &set, &old) == -1) { perror("sigprocmask"); return 1; }
    int fd[2]; if (pipe(fd) == -1) { perror("pipe"); return 1; }
    pid_t p = fork(); if (p < 0) { perror("fork"); return 1; }
    if (p == 0) { close(fd[0]); dup2(fd[1], 1); close(fd[1]); execlp("ls", "ls", "-l", (char *)NULL); perror("ls"); _exit(127); }
    pid_t q = fork(); if (q < 0) { perror("fork"); return 1; }
    if (q == 0) { close(fd[1]); dup2(fd[0], 0); close(fd[0]); execlp("wc", "wc", "-l", (char *)NULL); perror("wc"); _exit(127); }
    close(fd[0]); close(fd[1]); waitpid(p, NULL, 0); waitpid(q, NULL, 0);
    sigprocmask(SIG_SETMASK, &old, NULL);
    return 0;
}
