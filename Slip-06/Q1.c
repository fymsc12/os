/* Display files modified in a selected month */
#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "Usage: %s month-number(1-12)\n", argv[0]); return 1; }
    int month = atoi(argv[1]);
    if (month < 1 || month > 12) { fprintf(stderr, "Month must be 1 to 12\n"); return 1; }
    DIR *d = opendir("."); if (!d) { perror("opendir"); return 1; }
    struct dirent *e; struct stat st;
    while ((e = readdir(d)) != NULL) {
        if (stat(e->d_name, &st) == 0) {
            struct tm *t = localtime(&st.st_mtime);
            if (t && t->tm_mon + 1 == month) printf("%s\n", e->d_name);
        }
    }
    closedir(d); return 0;
}
