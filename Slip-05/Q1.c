/* List files and count entries in current directory */
#include <stdio.h>
#include <dirent.h>

int main(void) {
    DIR *d = opendir(".");
    if (!d) { perror("opendir"); return 1; }
    struct dirent *e;
    int count = 0;
    while ((e = readdir(d)) != NULL) {
        if (e->d_name[0] == '.') continue;
        printf("%s\n", e->d_name);
        count++;
    }
    closedir(d);
    printf("Total entries: %d\n", count);
    return 0;
}
