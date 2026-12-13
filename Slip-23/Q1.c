/* Check whether command-line files exist */
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc < 2) { fprintf(stderr, "Usage: %s file...\n", argv[0]); return 1; }
    for (int i = 1; i < argc; i++) {
        if (access(argv[i], F_OK) == 0) printf("%s: present\n", argv[i]);
        else printf("%s: not present\n", argv[i]);
    }
    return 0;
}
