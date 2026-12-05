#ifndef LOGGER_H
#define LOGGER_H

int logger_start(void);
void logger_write(const char *format, ...);
void logger_close(void);

#endif
