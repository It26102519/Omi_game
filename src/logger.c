#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <sys/stat.h>
#include <time.h>

#include "logger.h"

static FILE *log_file = NULL;

static void ensure_logs_directory(void)
{
    if (mkdir("logs", 0755) != 0 && errno != EEXIST) {
        /* Proceed; fopen will report failure if directory is unusable */
    }
}

int logger_start(void)
{
    time_t now;
    struct tm *tm_info;
    char time_buf[32];

    ensure_logs_directory();

    log_file = fopen("logs/game.log", "a");
    if (log_file == NULL) {
        return 0;
    }

    now = time(NULL);
    tm_info = localtime(&now);
    if (tm_info != NULL &&
        strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", tm_info) > 0) {
        fprintf(log_file, "\n=== New Omi Match [%s] ===\n", time_buf);
    } else {
        fprintf(log_file, "\n=== New Omi Match ===\n");
    }

    fflush(log_file);
    return 1;
}

void logger_write(const char *format, ...)
{
    va_list arguments;

    if (log_file == NULL) {
        return;
    }

    va_start(arguments, format);
    vfprintf(log_file, format, arguments);
    va_end(arguments);

    fflush(log_file);
}

void logger_close(void)
{
    if (log_file != NULL) {
        fprintf(log_file, "=== Match Log Closed ===\n");
        fclose(log_file);
        log_file = NULL;
    }
}
