/* Print file type and inode number for command-line filenames */
#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>

const char *file_type(mode_t m) {
    if (S_ISREG(m)) return "Regular file";
    if (S_ISDIR(m)) return "Directory";
    if (S_ISCHR(m)) return "Character device";
    if (S_ISBLK(m)) return "Block device";
    if (S_ISFIFO(m)) return "FIFO/Pipe";
    if (S_ISLNK(m)) return "Symbolic link";
    if (S_ISSOCK(m)) return "Socket";
    return "Unknown";
}
int main(int argc, char *argv[]) {
    struct stat st;
    if (argc < 2) { fprintf(stderr, "Usage: %s file...\n", argv[0]); return 1; }
    for (int i = 1; i < argc; i++) {
        if (lstat(argv[i], &st) == -1) { perror(argv[i]); continue; }
        printf("%s: Type = %s, Inode = %lu\n", argv[i], file_type(st.st_mode),
               (unsigned long)st.st_ino);
    }
    return 0;
}
