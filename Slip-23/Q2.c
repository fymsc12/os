/* Identify file type using stat() */
#include <stdio.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    struct stat st;
    if (argc != 2) { fprintf(stderr, "Usage: %s filename\n", argv[0]); return 1; }
    if (lstat(argv[1], &st) == -1) { perror("lstat"); return 1; }
    if (S_ISDIR(st.st_mode)) puts("Directory");
    else if (S_ISCHR(st.st_mode)) puts("Character device");
    else if (S_ISBLK(st.st_mode)) puts("Block device");
    else if (S_ISREG(st.st_mode)) puts("Regular file");
    else if (S_ISFIFO(st.st_mode)) puts("FIFO or pipe");
    else if (S_ISLNK(st.st_mode)) puts("Symbolic link");
    else if (S_ISSOCK(st.st_mode)) puts("Socket");
    else puts("Unknown file type");
    return 0;
}
