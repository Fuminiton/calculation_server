#ifndef HTTP_SERVER_HTTP_RESPONSE_H
#define HTTP_SERVER_HTTP_RESPONSE_H

#include <stddef.h>

#define MAX_RESPONSE_SIZE 8192
#define MAX_RESULT_STR    32

#define HTTP_OK             200
#define HTTP_BAD_REQUEST    400
#define HTTP_NOT_FOUND      404
#define HTTP_INTERNAL_ERROR 500

void response_build(char *buffer, size_t buffer_size,
                    int status_code, const char *status_text,
                    size_t content_length, const char *content);
void response_build_success(char *buffer, size_t buffer_size, int result);
void response_build_error(char *buffer, size_t buffer_size,
                          int status_code, const char *message);

#endif /* HTTP_SERVER_HTTP_RESPONSE_H */
