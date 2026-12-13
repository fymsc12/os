/* Sort command-line filenames by ascending file size */
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

struct Item { char *name; off_t size; };
int main(int argc, char *argv[]) {
    if (argc < 2) { fprintf(stderr, "Usage: %s file1 file2 ...\n", argv[0]); return 1; }
    int n = argc - 1; struct Item *a = calloc(n, sizeof(*a)); if (!a) return 1;
    int used = 0;
    for (int i = 1; i < argc; i++) {
        struct stat st;
        if (stat(argv[i], &st) == -1) { perror(argv[i]); continue; }
        a[used++] = (struct Item){argv[i], st.st_size};
    }
    for (int i = 0; i < used; i++) for (int j = i + 1; j < used; j++)
        if (a[i].size > a[j].size) { struct Item t = a[i]; a[i] = a[j]; a[j] = t; }
    for (int i = 0; i < used; i++) printf("%s : %lld bytes\n", a[i].name, (long long)a[i].size);
    free(a); return 0;
}
