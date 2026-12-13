/* Run a command with a five-second timeout */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

volatile sig_atomic_t child_done = 0;
volatile sig_atomic_t timed_out = 0;

void on_alarm(int sig) { (void)sig; timed_out = 1; }
void on_child(int sig) { (void)sig; child_done = 1; }

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s command [args...]\n", argv[0]);
        return 1;
    }

    struct sigaction sa = {0};
    sa.sa_handler = on_alarm;
    sigaction(SIGALRM, &sa, NULL);
    sa.sa_handler = on_child;
    sigaction(SIGCHLD, &sa, NULL);

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid == 0) {
        execvp(argv[1], &argv[1]);
        perror("execvp");
        _exit(127);
    }

    alarm(5);
    while (!child_done && !timed_out)
        pause();

    if (timed_out && !child_done) {
        printf("Time limit exceeded. Killing child process.\n");
        kill(pid, SIGKILL);
    }
    alarm(0);

    int status;
    if (waitpid(pid, &status, 0) == -1) { perror("waitpid"); return 1; }
    if (WIFEXITED(status))
        printf("Child exited with status %d\n", WEXITSTATUS(status));
    else if (WIFSIGNALED(status))
        printf("Child terminated by signal %d\n", WTERMSIG(status));
    return 0;
}
