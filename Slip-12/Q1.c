/* Display terminated child process exit status */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t p = fork();
    if (p < 0) { perror("fork"); return 1; }
    if (p == 0) { printf("Child process is exiting.\n"); _exit(7); }
    int status;
    if (waitpid(p, &status, 0) == -1) { perror("waitpid"); return 1; }
    if (WIFEXITED(status)) printf("Child exit status: %d\n", WEXITSTATUS(status));
    else if (WIFSIGNALED(status)) printf("Child terminated by signal: %d\n", WTERMSIG(status));
    return 0;
}
