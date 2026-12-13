/* Child handles SIGHUP, SIGINT and SIGQUIT */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void child_handler(int sig) {
    if (sig == SIGQUIT) {
        const char msg[] = "\nMy Papa has Killed me!!!\n";
        write(STDOUT_FILENO, msg, sizeof(msg)-1);
        _exit(0);
    }
    if (sig == SIGHUP) write(STDOUT_FILENO, "Child caught SIGHUP\n", 20);
    if (sig == SIGINT) write(STDOUT_FILENO, "Child caught SIGINT\n", 20);
}
int main(void) {
    pid_t p = fork();
    if (p < 0) { perror("fork"); return 1; }
    if (p == 0) {
        signal(SIGHUP, child_handler); signal(SIGINT, child_handler);
        signal(SIGQUIT, child_handler);
        while (1) pause();
    }
    for (int i = 0; i < 5; i++) { sleep(3); kill(p, (i % 2) ? SIGINT : SIGHUP); }
    kill(p, SIGQUIT);
    waitpid(p, NULL, 0);
    return 0;
}
