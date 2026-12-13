/* Redirect standard output to output.txt using open() and dup2() */
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int main(void) {
    int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) { perror("open"); return 1; }
    if (dup2(fd, STDOUT_FILENO) < 0) { perror("dup2"); close(fd); return 1; }
    close(fd);
    printf("Standard output is redirected to output.txt\n");
    printf("This line is stored in the file.\n");
    return 0;
}
