/* List regular files larger than n bytes */
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "Usage: %s size-in-bytes\n", argv[0]); return 1; }
    long long limit = atoll(argv[1]);
    DIR *d = opendir("."); if (!d) { perror("opendir"); return 1; }
    struct dirent *e; struct stat st;
    while ((e = readdir(d)) != NULL) {
        if (stat(e->d_name, &st) == 0 && S_ISREG(st.st_mode) && st.st_size > limit)
            printf("%s (%lld bytes)\n", e->d_name, (long long)st.st_size);
    }
    closedir(d); return 0;
}
