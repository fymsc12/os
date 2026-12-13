/* Child sends SIGALRM to parent */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

volatile sig_atomic_t alarm_fired = 0;
void handle_alarm(int sig) { (void)sig; alarm_fired = 1; }

int main(void) {
    signal(SIGALRM, handle_alarm);
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid == 0) {
        sleep(2);
        kill(getppid(), SIGALRM);
        _exit(0);
    }
    while (!alarm_fired) pause();
    printf("Alarm is fired: parent caught SIGALRM.\n");
    wait(NULL);
    return 0;
}
