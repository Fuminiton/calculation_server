#include <stdlib.h>
#include <string.h>
#include "utils.h"
#include "http_request.h"

HTTPRequest *request_create(void) {
    HTTPRequest *request = xmalloc(sizeof(HTTPRequest));
    return request;
}

int request_parse(HTTPRequest *request, const char *buffer) {
    const char *p = buffer;
    const char *first_space;
    const char *second_space;
    const char *first_newline;

    if (!request || !buffer) {
        return -1;
    }

    /* メソッドまでの最初のスペースを探す */
    first_space = strchr(p, ' ');
    if (!first_space || first_space - p == 0) {
        log_error("Invalid HTTP request format: no method");
        return -1;
    }

    /* パスまでの2番目のスペースを探す */
    second_space = strchr(first_space + 1, ' ');
    if (!second_space || second_space - (first_space + 1) == 0) {
        log_error("Invalid HTTP request format: no uri");
        return -1;
    }

    /* プロトコルまでの改行を探す */
    first_newline = strchr(second_space + 1, '\n');
    if (!first_newline) {
        first_newline = strchr(second_space + 1, '\r');
    }
    if (!first_newline || first_newline - (second_space + 1) == 0) {
        log_error("Invalid HTTP request format: no protocol");
        return -1;
    }

    /* バッファとポインタを保存（ゼロコピー） */
    request->buffer = buffer;
    request->method = p;
    request->method_len = first_space - p;
    request->uri = first_space + 1;
    request->uri_len = second_space - (first_space + 1);
    request->protocol = second_space + 1;
    request->protocol_len = first_newline - (second_space + 1);

    return 0;
}

void request_free(HTTPRequest *request) {
    if (!request) {
        return;
    }
    free(request);
}
