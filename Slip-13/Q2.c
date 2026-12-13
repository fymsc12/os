/* List current-directory names beginning with a given prefix */
#include <stdio.h>
#include <string.h>
#include <dirent.h>

int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "Usage: %s prefix\n", argv[0]); return 1; }
    DIR *d = opendir("."); if (!d) { perror("opendir"); return 1; }
    struct dirent *e; size_t len = strlen(argv[1]); int found = 0;
    while ((e = readdir(d)) != NULL) {
        if (strncmp(e->d_name, argv[1], len) == 0) { puts(e->d_name); found = 1; }
    }
    if (!found) puts("No matching files found.");
    closedir(d); return 0;
}
