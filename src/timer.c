/*  timer.c
    high resolution timer as an alternative to /bin/time
    Copyright © Bill Waller 2025, 2026
    MIT License
    billxwaller@gmail.com
    7t5v3xbwlf
 */

// modern alternative for /bin/time, GNU time, and BSD time
//
// Useful standardized output without a custom format string.
//
// GNU time and BSD time are feature rich implementations conforming to the
// POSIX standard for time and resource usage reporting, but their default
// behavior is not ideal for analyzing and benchmarking modern applications.
// time's output is somewhat difficult to read and parse, it reports time in
// centiseconds, which is inadequate for many modern programs, and it generally
// requires a custom format string to produce usable output.
//
// timer is a scaled down implementation that provides minimal, but useful
// output for performance analysis and benchmarking. It doesn't do anything
// that GNU and BSD time don't, but it simplifies usage by producing usable
// output by default. Its output is easy to read and parse, it reports time in
// milliseconds, and it shows context switches by default. The useer gets
// repeatable, standardized output without having to remember and specify a
// complicated custom format string. This makes timer ideal for "on-the-fly"
// performance tuning and benchmarking modern applications. In addition, timer's
// source code is small, and easy to read, understand, and modify, making it an
// ideal resource, as a starting point, for developing custom timer
// implementations.
//
// The following statistics are reported by GNU and BSD time and timer:
//
// real - elapsed (wall clock) time in seconds
// user - time executing user instructions in seconds
// sys  - time executing kernel instructions in seconds
// cpu  - sum of run times for all cpus in percent
// maxrss - maximum memory resident set size in kilobytes
// minflt - minor page faults
// majflt - major page faults
// nvcsw - voluntary context switches
// nivcsw - involuntary context switches
//
// The following statistics reported by /bin/time are not currently reported by
// timer:
//
// - signals received
// - socket messages sent and received
// - swaps
// - file system inputs and outputs
// - average resident set size of the process
// - average size of the process's unshared data area
// - average size of the process's unshared stack area
// - average size of the process's unshared text area
// - page size
// - command name and arguments
// - exit status
//
// The following options are not currently supported by timer:
//
// -f format, --format=format
// -p, --portability
// -a, --append
// -v, --verbose
// -q, --quiet
//
//
#define _GNU_SOURCE

#include <errno.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define MAXARGS 32
#define MAXLEN 256

static double timespec_diff_sec(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1e9;
}
static double timeval_to_sec(struct timeval tv) {
    return (double)tv.tv_sec + (double)tv.tv_usec / 1e6;
}
int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <command> [args...]\n", argv[0]);
        return 1;
    }
    char *eargv[MAXARGS];
    struct timespec start, end;
    FILE *out_fp = stdout;
    if (argc > 1 && ((strcmp(argv[1], "--help") == 0) ||
                     (strcmp(argv[1], "-h") == 0))) {
        printf("Usage: %s [-o output_file] <command>\n", argv[0]);
        printf("Run command and report time and resource usage.\n");
        printf("Options:\n");
        printf("  -o output_file   Write output to specified file. \n");
        printf("  -h, --help       Show this help message and exit.\n\n");
        printf("Output:\n");
        printf(" Label - Description\n");
        printf("------ - ----------------------------------\n");
        printf("  real - elapsed (wall clock)              \n");
        printf("  user - time executing user instructions  \n");
        printf("   sys - time executing kernel instructions\n");
        printf("   cpu - sum of run times for all cpus     \n");
        printf("maxrss - maximum memory resident set size  \n");
        printf("minflt - minor page faults                 \n");
        printf("majflt - major page faults                 \n");
        printf(" nvcsw - voluntary context switches        \n");
        printf("nivcsw - involuntary context switches      \n");
        return 0;
    }
    if (argc == 1) {
        fprintf(stderr, "Usage: %s <command> [-o output_file]\n", argv[0]);
        return 1;
    }
    if (argc > 2 && strcmp(argv[1], "-o") == 0) {
        out_fp = fopen(argv[2], "w");
        if (out_fp == NULL) {
            perror("fopen");
            return 1;
        }
        optind = 3;
    } else {
        out_fp = stdout;
        optind = 1;
    }
    int eargc = 0;
    for (int i = optind; i < argc; i++) {
        if (argv[i][0] == '>' || argv[i][0] == '<' || argv[i][0] == '|')
            break;
        eargv[eargc++] = argv[i];
    }
    eargv[argc - optind] = NULL;
    if (clock_gettime(CLOCK_MONOTONIC, &start) == -1) {
        perror("clock_gettime");
        return 1;
    }
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }
    if (pid == 0) {
        execvp(eargv[0], eargv);
        perror("execvp");
        _exit(errno == ENOENT ? 127 : 126);
    }
    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    int status;
    struct rusage ru;
    if (wait4(pid, &status, 0, &ru) == -1) {
        perror("wait4");
        return EXIT_FAILURE;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double real = timespec_diff_sec(start, end);
    double user = timeval_to_sec(ru.ru_utime);
    double sys = timeval_to_sec(ru.ru_stime);
    double cpu = (real > 0.0) ? ((user + sys) / real) * 100.0 : 0.0;
    fprintf(out_fp, "real %3.3fs, user %3.3fs, sys  %3.3fs, cpu %.1f%%\n", real, user, sys, cpu);
    fprintf(out_fp, "maxrss %ld KB, minflt %ld, majflt %ld", ru.ru_maxrss, ru.ru_minflt, ru.ru_majflt);
    fprintf(out_fp, ", nvcsw %ld, nivcsw %ld\n", ru.ru_nvcsw, ru.ru_nivcsw);
    fclose(out_fp);
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    if (WIFSIGNALED(status)) {
        return 128 + WTERMSIG(status);
    }
    return EXIT_FAILURE;
}
