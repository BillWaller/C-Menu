/*  rsh_daemon.c
    spawn a daemon process to run in background
    Copyright © Bill Waller 2025, 2026
    MIT License
    billxwaller@gmail.com
    7t5x0xbwlf
 */

#define _GNU_SOURCE
#ifdef RSH_PAM
#include <security/pam_appl.h>
#include <security/pam_misc.h>
#endif
#include <argp.h>
#include <fcntl.h>
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <syslog.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

#ifdef __USE_GNU_GETTEXT
#include <libintl.h>
#define _(String) gettext(String)
#define gettext_noop(String) String
#define N_(String) gettext_noop(String)
#else
#define _(String) (String)
#define N_(String) String
#define textdomain(Domain)
#define bindtextdomain(Package, Directory)
#endif

#define MAXARGS 100
#define HOST "localhost"
#ifndef MAXLEN
#define MAXLEN 256
#endif

#ifdef VERBOSE
bool F_VERBOSE = true;
#else
bool F_VERBOSE = false;
#endif

#ifdef RSH_PAM
static struct pam_conv conv = {
    misc_conv,
    NULL};
#endif
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

typedef enum {
    RSH_BACKGROUND,
    RSH_DETACH,
    RSH_DIRECT,
    RSH_SHELL,
    UNKNOWN
} RSHType;

#define MAXARGS 100
#define MAXLEN 256
// char *file_name[MAXLEN + 1];

size_t strnz__cat(char *, const char *, size_t);
size_t strnz__cpy(char *, const char *, size_t);
void ABEND(int rc, const char *err_msg);
char *iso8601_timestamp(char *buf, size_t n, bool local);
int open_log();
size_t vssnprintf(char *buf, size_t buf_size, const char *format, va_list args);
size_t ssnprintf(char *buf, size_t buf_size, const char *format, ...);

const char *argp_program_version = "v1.0";
const char *argp_program_bug_address = "billxwaller@gmail.com";
static char doc[] = "spawn a daemon process";
static char args_doc[] = "";

static struct argp_option options[] = {
    {"command", 'c', 0, 0, "command to execute", 0},
    {"alias", 'p', 0, 0, "alias", 0},
    {"in_dir", 'i', "dir", 0, "run in dir", 0},
    {"log_file", 'l', "file", 0, "log file", 0},
    {"direct", 'd', 0, 0, "direct", 0},
    {"detach", 'D', 0, 0, "detach", 0},
    {"background", 'b', 0, 0, "backgroundd", 0},
    {"shell", 's', "f", 0, "run in shell", 0},
    {}};

struct DaemonOpts {
    char command[MAXLEN];
    char alias[MAXLEN];
    char run_in_dir[MAXARGS];
    char log_file[MAXARGS];
    int type;
    int argc;
    char *argv[MAXARGS];
};

static error_t parse_opt(int key, char *arg, struct argp_state *state) {
    struct DaemonOpts *daemon_opts = state->input;
    switch (key) {
    case 'a':
        strncpy(daemon_opts->alias, arg, MAXLEN);
        break;
    case 'c':
        strncpy(daemon_opts->command, arg, MAXLEN);
        break;
    case 'i':
        strncpy(daemon_opts->run_in_dir, arg, MAXLEN);
        break;
    case 'l':
        strncpy(daemon_opts->log_file, arg, MAXLEN);
        break;
    case 'b':
        daemon_opts->type = RSH_BACKGROUND;
        break;
    case 'D':
        daemon_opts->type = RSH_DETACH;
        break;
    case 'd':
        daemon_opts->type = RSH_DIRECT;
        break;
    case 's':
        daemon_opts->type = RSH_SHELL;
        break;
    case ARGP_KEY_ARG:
        if (state->arg_num == 0 || state->arg_num == 1) {
            daemon_opts->argv[state->arg_num] = arg;
            daemon_opts->argc = state->arg_num + 1;
            break;
        case ARGP_KEY_END:
            break;
        default:
            return ARGP_ERR_UNKNOWN;
        }
        return 0;
    }
    return 0;
}
static struct argp argp = {options, parse_opt, args_doc, doc,
                           nullptr, nullptr, nullptr};
#define BLACK(str) "\033[30m" str "\033[0m"
#define RED(str) "\033[31m" str "\033[0m"
#define GREEN(str) "\033[32m" str "\033[0m"
#define YELLOW(str) "\033[33m" str "\033[0m"
#define BLUE(str) "\033[34m" str "\033[0m"
#define MAGENTA(str) "\033[35m" str "\033[0m"
#define CYAN(str) "\033[36m" str "\033[0m"
#define WHITE(str) "\033[37m" str "\033[0m"
#define ORANGE(str) "\033[38;5;208m" str "\033[0m"
#define BBLACK(str) "\033[90m" str "\033[0m"
#define BRED(str) "\033[91m" str "\033[0m"
#define BGREEN(str) "\033[92m" str "\033[0m"
#define BYELLOW(str) "\033[93m" str "\033[0m"
#define BBLUE(str) "\033[94m" str "\033[0m"
#define BCYAN(str) "\033[96m" str "\033[0m"
#define BMAGENTA(str) "\033[95m" str "\033[0m"
#define BWHITE(str) "\033[97m" str "\033[0m"
#define BOLD(str) "\033[1m" str "\033[0m"
#define UNDERLINE(str) "\033[4m" str "\033[0m"
#define REVERSE(str) "\033[7m" str "\033[0m"
#define RESET(str) "\033[0m" str "\033[0m"
#define CLEAR_SCREEN "\033[2J\033[H"
#define ANSI_RESET "\033[0m"
#define MAX_LOG_SIZE (10 * 1024 * 1024)
#define MAX_LOG_REC_LEN 4096
#define LOG_LEVEL_LIST(X) \
    X(FATAL)              \
    X(ERROR)              \
    X(WARN)               \
    X(INFO)               \
    X(VERBOSE)            \
    X(DEBUG)              \
    X(SILENT)
#define AS_ENUM(NAME) NAME,
typedef enum {
    LOG_LEVEL_LIST(AS_ENUM)
        LOG_LEVEL_COUNT
} LogLevel;
typedef struct {
    int fd;
    char file_spec[MAXLEN];
    LogLevel min_level;
    bool localtime;
    char timestamp[32];
    char *color[LOG_LEVEL_COUNT];
    char *level[LOG_LEVEL_COUNT];
} UiLogContext;
extern UiLogContext log_ctx;

ATTR_FORMAT(printf, 5, 6)
void log_write(const LogLevel level,
               const char *file,
               const char *func,
               const int line,
               const char *fmt, ...);

#define log(level, fmt, ...)                                                    \
    {                                                                           \
        if (level <= log_ctx.min_level) {                                       \
            log_write(level, __FILE__, __func__, __LINE__, fmt, ##__VA_ARGS__); \
        }                                                                       \
    }

#if defined(__has_c_attribute)
#if __has_c_attribute(gnu::format)
#define ATTR_FORMAT(archetype, fmt_idx, first_arg) [[gnu::format(archetype, fmt_idx, first_arg)]]
#endif
#endif

#ifndef ATTR_FORMAT
#if defined(__GNUC__) || defined(__clang__)
#define ATTR_FORMAT(archetype, fmt_idx, first_arg) __attribute__((format(archetype, fmt_idx, first_arg)))
#else
#define ATTR_FORMAT(archetype, fmt_idx, first_arg) /* Unsupported compiler, strip attribute */
#endif
#endif

#define Ctrl(x) ((x) & 0x1f)

int main(int argc, char **argv) {

    struct DaemonOpts daemon_opts = {};
    argp_parse(&argp, argc, argv, 0, 0, &daemon_opts);

    char *cargv[MAXLEN];
    int cargc = 0;
    char exec_cmd[MAXLEN] = "/usr/bin/bash";
    char *p;
    if (daemon_opts.type == RSH_SHELL) {
        if ((p = getenv("SHELL")))
            strncpy(exec_cmd, p, MAXLEN - 1);
        cargv[cargc++] = exec_cmd;
    }
    cargc = 1;
    for (int i = 1; i < daemon_opts.argc; i++) {
        if (cargc >= MAXARGS - 1) {
            fprintf(stderr, _("Too many arguments\n"));
            exit(EXIT_FAILURE);
        }
        cargv[cargc++] = strdup(daemon_opts.argv[i]);
    }
    cargv[cargc] = nullptr;
    if (daemon_opts.command[0] != '\0')
        strncpy(exec_cmd, daemon_opts.command, MAXLEN - 1);
    if (strcmp(argv[0], "rsh_background") == 0)
        daemon_opts.type = RSH_BACKGROUND;
    else if (strcmp(argv[0], "rsh_direct") == 0)
        daemon_opts.type = RSH_DIRECT;
    else if (strcmp(argv[0], "rsh_detach") == 0)
        daemon_opts.type = RSH_DETACH;
    else if (strcmp(argv[0], "rsh_shell") == 0)
        daemon_opts.type = RSH_SHELL;
    pid_t pid = fork();
}

#ifdef ASDF
if (pid < 0)
    exit(EXIT_FAILURE);
if (pid > 0)
    exit(EXIT_SUCCESS);
if (setsid() < 0)
    exit(EXIT_FAILURE);
pid = fork();
if (pid < 0)
    exit(EXIT_FAILURE);
if (pid > 0)
    exit(EXIT_SUCCESS);
#endif
umask(0);
if (daemon_opts.run_in_dir[0] != '\0')
    chdir(daemon_opts.run_in_dir);
#ifdef ASDF
long max = sysconf(_SC_OPEN_MAX);
for (long fd = 0; fd < max; fd++) {
    close(fd);
}
int nullfd = open("/dev/null", O_RDWR);
if (nullfd < 0)
    exit(EXIT_FAILURE);
dup2(nullfd, STDIN_FILENO);
dup2(nullfd, STDOUT_FILENO);
dup2(nullfd, STDERR_FILENO);
#endif
switch (pid) {
case -1:
    ABEND(EXIT_FAILURE, _("fork() fatal error"));
    break;
case 0: // Child
    if (argv[0] && strstr(argv[0], "rsh")) {
        if (setuid(0) || setgid(0))
            ABEND(EXIT_FAILURE, _("setuid(0) fatal error"));
        struct rlimit rl;
        getrlimit(RLIMIT_FSIZE, &rl);
        rl.rlim_cur = RLIM_INFINITY;
        rl.rlim_max = RLIM_INFINITY;
        setrlimit(RLIMIT_FSIZE, &rl);
    }
    setenv("USER", "root", 1);
    execvp(exec_cmd, cargv);
    ABEND(EXIT_FAILURE, _("execvp() fatal error"));
    break;
default: // Parent
    waitpid(pid, &status, 0);
    for (int i = 0; i < cargc; i++)
        free(cargv[i]);
#ifdef F_VERBOSE
    if (WIFEXITED(status)) {
        rc = WEXITSTATUS(status);
        if (rc != 0)
            ABEND(rc, _("Child process exited"));
    } else {
        if (WIFSIGNALED(status)) {
            rc = WTERMSIG(status);
            ABEND(rc, _("Child process terminated by signal"));
        } else
            ABEND(EXIT_FAILURE, _("Child process terminated abnormally"));
    }
#endif
    break;
}
exit(EXIT_SUCCESS);
}
void ABEND(int rc, const char *err_msg) {
    fprintf(stderr, "Error %d: %s\n", rc, err_msg);
    exit(EXIT_FAILURE);
}
size_t strnz__cpy(char *d, const char *s, size_t max_len) {
    char *e;
    size_t len = 0;
    if (max_len == 0) {
        if (max_len > 0)
            *d = '\0';
        return 0;
    }
    e = d + max_len;
    while (*s != '\0' && *s != '\n' && *s != '\r' && d < e) {
        *d++ = *s++;
        len++;
    }
    *d = '\0';
    return len;
}
size_t strnz__cat(char *d, const char *s, size_t max_len) {
    char *e;
    size_t len = 0;
    if (max_len == 0) {
        if (max_len > 0)
            *d = '\0';
        return 0;
    }
    e = d + max_len;
    while (*d != '\0' && *d != '\n' && *d != '\r' && d < e) {
        d++;
        len++;
    }
    while (*s != '\0' && *s != '\n' && *s != '\r' && d < e) {
        *d++ = *s++;
        len++;
    }
    *d = '\0';
    return len;
}
char *iso8601_timestamp(char *buf, size_t n, bool local) {
    if (buf == NULL)
        return NULL;
    time_t t = time(NULL);
    struct tm *tp = local ? localtime(&t) : gmtime(&t);
    if (local) {
        strftime(buf, n, _("%Y-%m-%dT%H:%M:%S%z"), tp);
    } else {
        strftime(buf, n, _("%Y-%m-%dT%H:%M:%SZ"), tp);
    }
    return buf;
}
int open_log() {
    if (log_ctx.fd == -1) {
        char *user = getenv("USER");
        time_t t = time(NULL);
        struct tm tp;
        localtime_r(&t, &tp);
        char time_s[16];
        strftime(time_s, 100, "%Y%m%d%H%M%S", &tp);
        ssnprintf(log_ctx.file_spec, MAXLEN - 1, "/tmp/%s_%s.log", user, time_s);
        log_ctx.fd = open(log_ctx.file_spec, O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (log_ctx.fd == -1) {
            ssnprintf(em0, MAXLEN - 1, _("Failed to open log file: %s"), log_ctx.file_spec);
            ssnprintf(em1, MAXLEN - 1, _("Error: %s"), strerror(errno));
            ssnprintf(em2, MAXLEN - 1, "%s: line: %d", __FILE__, __LINE__ - 4);
            ssnprintf(em3, MAXLEN - 1, _("remedy: delete %s and try again"), log_ctx.file_spec);
            fprintf(stderr, "%s\n%s\n%s\n%s\n", em0, em1, em2, em3);
            exit(EXIT_FAILURE);
        }
    }
    char ttyname[MAXLEN];
    char cmenu_user[MAXLEN];
    char *p = getenv(_("USER"));
    strnz__cpy(cmenu_user, p, MAXLEN - 1);
    if (ttyname_r(STDERR_FILENO, ttyname, sizeof(ttyname)) == 0)
        strnz__cpy(em0, ttyname, MAXLEN - 1);
    ssnprintf(em0, MAXLEN - 1, _("Ui_Log started by user '%s' on terminal '%s'"), cmenu_user, ttyname);
    log(INFO, "%s:", em0);
    return log_ctx.fd;
}

size_t vssnprintf(char *buf, size_t buf_size, const char *format, va_list args) {
    /* Handle edge cases: an explicit NULL buffer or zero size */
    if (buf == NULL || buf_size == 0)
        return 0;
    int result = vsnprintf(buf, buf_size, format, args);
    if (result < 0) {
        buf[0] = '\0';
        return 0;
    }
    size_t bytes_written = (size_t)result;
    /* Check if the output was truncated due to buffer limits.
     * vsnprintf returns the total bytes *needed*, not bytes written. */
    if (bytes_written >= buf_size)
        return buf_size - 1; // Return the exact length of the truncated string
    return bytes_written;
}

ATTR_FORMAT(printf, 3, 4)
size_t ssnprintf(char *buf, size_t buf_size, const char *format, ...) {
    if (buf == nullptr || format == nullptr || buf_size == 0)
        return 0;
    va_list args;
    size_t result;
    va_start(args, format);
    result = vssnprintf(buf, buf_size, format, args);
    va_end(args);
    return result;
}
