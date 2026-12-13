/* Display file properties using stat() */
#include <stdio.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    struct stat st;
    if (argc != 2) { fprintf(stderr, "Usage: %s filename\n", argv[0]); return 1; }
    if (stat(argv[1], &st) == -1) { perror("stat"); return 1; }
    printf("Inode number : %lu\n", (unsigned long)st.st_ino);
    printf("Hard links   : %lu\n", (unsigned long)st.st_nlink);
    printf("Permissions  : %o\n", st.st_mode & 0777);
    printf("File size    : %lld bytes\n", (long long)st.st_size);
    printf("Access time  : %s", ctime(&st.st_atime));
    printf("Modify time  : %s", ctime(&st.st_mtime));
    printf("Change time  : %s", ctime(&st.st_ctime));
    return 0;
}
