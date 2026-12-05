#include <stdarg.h>
#include <stdio.h>

#include "logger.h"

static FILE *log_file = NULL;

int logger_start(void)
{
    log_file = fopen("logs/game.log", "a");

    if (log_file == NULL) {
        return 0;
    }

    fprintf(log_file, "\n=== New Omi Game ===\n");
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
        fclose(log_file);
        log_file = NULL;
    }
}
