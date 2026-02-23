#ifndef HTTP_SERVER_UTILS_H
#define HTTP_SERVER_UTILS_H

#include <stddef.h>

void log_exit(const char *fmt, ...);
void log_error(const char *fmt, ...);
void log_info(const char *fmt, ...);
void *xmalloc(size_t size);

#endif /* HTTP_SERVER_UTILS_H */
