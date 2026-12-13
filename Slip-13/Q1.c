/* Suspend and resume a child process using signals */
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main(void) {
    pid_t p = fork();
    if (p < 0) { perror("fork"); return 1; }
    if (p == 0) {
        while (1) { puts("Child is running..."); fflush(stdout); sleep(1); }
    }
    sleep(3); puts("Parent: suspending child."); kill(p, SIGSTOP);
    sleep(3); puts("Parent: resuming child."); kill(p, SIGCONT);
    sleep(3); puts("Parent: terminating child."); kill(p, SIGTERM);
    waitpid(p, NULL, 0); return 0;
}
