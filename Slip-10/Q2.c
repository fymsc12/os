/* Send three messages from child to parent using an unnamed pipe */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main(void) {
    int fd[2];
    if (pipe(fd) == -1) { perror("pipe"); return 1; }
    pid_t p = fork();
    if (p < 0) { perror("fork"); return 1; }
    if (p == 0) {
        close(fd[0]);
        const char *messages[] = {"Hello World", "Hello SPPU", "Linux is Funny"};
        for (int i = 0; i < 3; i++) write(fd[1], messages[i], strlen(messages[i]) + 1);
        close(fd[1]); _exit(0);
    }
    close(fd[1]);
    char buf[128]; ssize_t n;
    while ((n = read(fd[0], buf, sizeof(buf))) > 0) {
        for (ssize_t i = 0; i < n; i++) if (buf[i] == '\0') putchar('\n'); else putchar(buf[i]);
    }
    close(fd[0]); waitpid(p, NULL, 0);
    return 0;
}
