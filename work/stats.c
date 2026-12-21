#include "error.h"
#include <errno.h>
#include <getopt.h>
#include <inttypes.h>
#include <limits.h>
#include <signal.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdnoreturn.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

#define Version VERSION
#include "version-etc.h"

#include "progname.h"
#include "resuse.h"
#include "rusage-kb.h"

enum {
    EXIT_CANCELED = 125,      /* Internal error prior to exec attempt.  */
    EXIT_CANNOT_INVOKE = 126, /* Program located, but not usable.  */
    EXIT_ENOENT = 127,        /* Could not find program to exec.  */
    EXIT_TIMEOUT = 124        /* Program execution exceeded the time limit. */
};

#define SIGNALLED_OFFSET 128

#define AUTHORS "David Keppel", "David MacKenzie", "Assaf Gordon"

/* A Pointer to a signal handler.  */
typedef RETSIGTYPE (*sighandler)();

void summarize(FILE *fp, char *fmt, char **command, RESUSE *resp) {

    r = resp->elapsed.tv_sec * 1000 + resp->elapsed.tv_usec / 1000;

    v = resp->ru.ru_utime.tv_sec * 1000 + resp->ru.ru_utime.TV_MSEC +
        resp->ru.ru_stime.tv_sec * 1000 + resp->ru.ru_stime.TV_MSEC;

    us_r = resp->elapsed.tv_usec;
    us_v = resp->ru.ru_utime.tv_usec + resp->ru.ru_stime.tv_usec;

    while (*fmt) {
        switch (*fmt) {
        case '%':
            switch (*++fmt) {
            case '%': /* Literal '%'.  */
                putc('%', fp);
                break;
            case 'C': /* The command that got timed.  */
                fprintargv(fp, command, " ");
                break;
            case 'D': /* Average unshared data size.  */
                fprintf(fp, "%" PRIuMAX,
                        MSEC_TO_TICKS(v) == 0
                            ? 0
                            : get_rusage_idrss_kb(&resp->ru) / MSEC_TO_TICKS(v) +
                                  get_rusage_isrss_kb(&resp->ru) / MSEC_TO_TICKS(v));
                break;
            case 'E':                             /* Elapsed real (wall clock) time.  */
                if (resp->elapsed.tv_sec >= 3600) /* One hour -> h:m:s.  */
                    fprintf(fp, "%ld:%02ld:%02ld",
                            (long int)(resp->elapsed.tv_sec / 3600),
                            (long int)((resp->elapsed.tv_sec % 3600) / 60),
                            (long int)(resp->elapsed.tv_sec % 60));
                else
                    fprintf(fp, "%ld:%02ld.%02ld", /* -> m:s.  */
                            (long int)(resp->elapsed.tv_sec / 60),
                            (long int)(resp->elapsed.tv_sec % 60),
                            (long int)(resp->elapsed.tv_usec / 10000));
                break;
            case 'F': /* Major page faults.  */
                fprintf(fp, "%ld", resp->ru.ru_majflt);
                break;
            case 'I': /* Inputs.  */
                fprintf(fp, "%ld", resp->ru.ru_inblock);
                break;

            case 'K': /* Average mem usage == data+stack+text.  */
                fprintf(fp, "%lu",
                        MSEC_TO_TICKS(v) == 0
                            ? 0
                            : (long unsigned int)(get_rusage_idrss_kb(&resp->ru) /
                                                      MSEC_TO_TICKS(v) +
                                                  get_rusage_isrss_kb(&resp->ru) /
                                                      MSEC_TO_TICKS(v) +
                                                  get_rusage_ixrss_kb(&resp->ru) / MSEC_TO_TICKS(v)));
                break;
            case 'M': /* Maximum resident set size.  */
                fprintf(fp, "%" PRIuMAX, get_rusage_maxrss_kb(&resp->ru));
                break;

            case 'O': /* Outputs.  */
                fprintf(fp, "%ld", resp->ru.ru_oublock);
                break;
            case 'P': /* Percent of CPU this job got.  */
                /* % cpu is (total cpu time)/(elapsed time).  */
                if (r > 0)
                    fprintf(fp, "%lu%%", (v * 100 / r));
                else if (us_r > 0)
                    fprintf(fp, "%lu%%", (us_v * 100 / us_r));
                else
                    fprintf(fp, "?%%");
                break;

            case 'R': /* Minor page faults (reclaims).  */
                fprintf(fp, "%ld", resp->ru.ru_minflt);
                break;
            case 'S': /* System time.  */
                fprintf(fp, "%ld.%02ld", (long int)resp->ru.ru_stime.tv_sec,
                        (long int)(resp->ru.ru_stime.TV_MSEC / 10));
                break;
            case 'U': /* User time.  */
                fprintf(fp, "%ld.%02ld", (long int)(resp->ru.ru_utime.tv_sec),
                        (long int)(resp->ru.ru_utime.TV_MSEC / 10));
                break;
            case 'W': /* Times swapped out.  */
                fprintf(fp, "%ld", resp->ru.ru_nswap);
                break;

            case 'X': /* Average shared text size.  */
                fprintf(fp, "%" PRIuMAX,
                        MSEC_TO_TICKS(v) == 0
                            ? 0
                            : get_rusage_ixrss_kb(&resp->ru) / MSEC_TO_TICKS(v));
                break;

            case 'Z': /* Page size.  */
                fprintf(fp, "%d", getpagesize());
                break;
            case 'c': /* Involuntary context switches.  */
                fprintf(fp, "%ld", resp->ru.ru_nivcsw);
                break;
            case 'e': /* Elapsed real time in seconds.  */
                fprintf(fp, "%ld.%02ld", (long int)resp->elapsed.tv_sec,
                        (long int)(resp->elapsed.tv_usec / 10000));
                break;
            case 'k': /* Signals delivered.  */
                fprintf(fp, "%ld", resp->ru.ru_nsignals);
                break;

            case 'p': /* Average stack segment.  */
                fprintf(fp, "%" PRIuMAX,
                        MSEC_TO_TICKS(v) == 0
                            ? 0
                            : get_rusage_isrss_kb(&resp->ru) / MSEC_TO_TICKS(v));
                break;

            case 'r': /* Incoming socket messages received.  */
                fprintf(fp, "%ld", resp->ru.ru_msgrcv);
                break;
            case 's': /* Outgoing socket messages sent.  */
                fprintf(fp, "%ld", resp->ru.ru_msgsnd);
                break;

            case 't': /* Average resident set size.  */
                fprintf(fp, "%" PRIuMAX,
                        MSEC_TO_TICKS(v) == 0
                            ? 0
                            : get_rusage_idrss_kb(&resp->ru) / MSEC_TO_TICKS(v));
                break;

            case 'w': /* Voluntary context switches.  */
                fprintf(fp, "%ld", resp->ru.ru_nvcsw);
                break;
            case 'x':
                fprintf(fp, "%d", resp->waitstatus);
                break;
            case '\0':
                putc('?', fp);
                return;
            default:
                putc('?', fp);
                putc(*fmt, fp);
            }
            ++fmt;
            break;
