/* Create n children and report cumulative user/kernel CPU time */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int n = (argc == 2) ? atoi(argv[1]) : 3;
    if (n < 1 || n > 50) { fprintf(stderr, "Use child count 1-50\n"); return 1; }
    struct rusage total = {0};
    for (int i = 0; i < n; i++) {
        pid_t p = fork();
        if (p < 0) { perror("fork"); return 1; }
        if (p == 0) {
            volatile unsigned long x = 0;
            for (unsigned long j = 0; j < 30000000UL; j++) x += j;
            _exit((int)(x & 0));
        }
        int status; struct rusage r;
        wait4(p, &status, 0, &r);
        total.ru_utime.tv_sec += r.ru_utime.tv_sec;
        total.ru_utime.tv_usec += r.ru_utime.tv_usec;
        total.ru_stime.tv_sec += r.ru_stime.tv_sec;
        total.ru_stime.tv_usec += r.ru_stime.tv_usec;
    }
    long usec = total.ru_utime.tv_usec; total.ru_utime.tv_sec += usec / 1000000; total.ru_utime.tv_usec = usec % 1000000;
    usec = total.ru_stime.tv_usec; total.ru_stime.tv_sec += usec / 1000000; total.ru_stime.tv_usec = usec % 1000000;
    printf("Children: %d\nUser CPU: %ld.%06ld sec\nKernel CPU: %ld.%06ld sec\n", n,
        (long)total.ru_utime.tv_sec, (long)total.ru_utime.tv_usec,
        (long)total.ru_stime.tv_sec, (long)total.ru_stime.tv_usec);
    return 0;
}
