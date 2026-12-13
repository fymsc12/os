/* Catch first Ctrl-C and exit on the second */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t count = 0;
void handle_int(int sig) {
    (void)sig;
    count++;
    if (count == 1) {
        const char msg[] = "\nFirst Ctrl-C caught. Press Ctrl-C again to exit.\n";
        write(STDOUT_FILENO, msg, sizeof(msg)-1);
    } else {
        const char msg[] = "\nSecond Ctrl-C: exiting.\n";
        write(STDOUT_FILENO, msg, sizeof(msg)-1);
        _exit(0);
    }
}
int main(void) {
    struct sigaction sa = {0};
    sa.sa_handler = handle_int;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
    printf("Press Ctrl-C.\n");
    while (1) pause();
}
