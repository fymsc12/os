/* Get and set process resource limits */
#include <stdio.h>
#include <sys/resource.h>

void show(int resource, const char *name) {
    struct rlimit r;
    if (getrlimit(resource, &r) == 0)
        printf("%s: soft=%llu hard=%llu\n", name,
               (unsigned long long)r.rlim_cur, (unsigned long long)r.rlim_max);
    else perror("getrlimit");
}
int main(void) {
    show(RLIMIT_NOFILE, "Open files");
    show(RLIMIT_AS, "Virtual memory");
    struct rlimit r;
    if (getrlimit(RLIMIT_NOFILE, &r) == 0) {
        if (r.rlim_cur > 64) r.rlim_cur = 64;
        if (setrlimit(RLIMIT_NOFILE, &r) == 0) puts("Open-file soft limit set to at most 64.");
        else perror("setrlimit");
    }
    show(RLIMIT_NOFILE, "Open files after change");
    return 0;
}
