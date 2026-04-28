#ifndef LOGGER_H
#define LOGGER_H

void logger_init(void);
void logger_log(const char *who, const char *fmt, ...);
void logger_destroy(void);

#endif
