#include <stdio.h>
#include <string.h>
#include "http_response.h"

void response_build(char *buffer, size_t buffer_size,
                    int status_code, const char *status_text,
                    size_t content_length, const char *content) {
    if (!buffer || !status_text || !content) {
        return;
    }
    snprintf(buffer, buffer_size,
            "HTTP/1.1 %d %s\r\n"
            "Content-Length: %zu\r\n"
            "\r\n"
            "%s",
            status_code, status_text,
            content_length, content
        );
}

void response_build_success(char *buffer, size_t buffer_size, int result) {
    char content[MAX_RESULT_STR];

    if (!buffer) {
        return;
    }
    snprintf(content, sizeof(content), "%d", result);
    response_build(buffer, buffer_size, HTTP_OK, "OK",
                strlen(content), content);
}

void response_build_error(char *buffer, size_t buffer_size,
                          int status_code, const char *message) {
    const char *status_text;

    if (!buffer || !message) {
        return;
    }
    switch (status_code) {
    case HTTP_BAD_REQUEST:
        status_text = "Bad Request";
        break;
    case HTTP_NOT_FOUND:
        status_text = "Not Found";
        break;
    case HTTP_INTERNAL_ERROR:
        status_text = "Internal Server Error";
        break;
    default:
        status_text = "Error";
    }
    response_build(buffer, buffer_size, status_code, status_text,
                strlen(message), message);
}
