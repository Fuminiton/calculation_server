#ifndef HTTP_SERVER_HTTP_REQUEST_H
#define HTTP_SERVER_HTTP_REQUEST_H

#include <stddef.h>

typedef struct {
    const char *buffer;      /* 元のバッファへのポインタ */
    size_t method_len;
    size_t uri_len;
    size_t protocol_len;
    const char *method;
    const char *uri;
    const char *protocol;
} HTTPRequest;

HTTPRequest *request_create(void);
int request_parse(HTTPRequest *request, const char *buffer);
void request_free(HTTPRequest *request);

#endif /* HTTP_SERVER_HTTP_REQUEST_H */
