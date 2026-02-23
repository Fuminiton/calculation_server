#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <signal.h>
#include "utils.h"
#include "http_request.h"
#include "http_response.h"
#include "calculation.h"
#include "server.h"

#define MAX_CONNECTIONS 10
#define BUFFER_SIZE     4096


/* =======================================================================
 * リクエストハンドラ
 * ==================================================================== */

static void server_handle_request(const HTTPRequest *request, int client_socket) {
    char response[MAX_RESPONSE_SIZE];
    ssize_t bytes_written;
    const char *const calc_prefix = "/calc?query=";
    const size_t prefix_len = strlen(calc_prefix);

    if (!request) {
        return;
    }

    /* メソッドチェック（ポインタと長さを使用） */
    if (request->method_len != 3 || strncmp(request->method, "GET", 3) != 0) {
        response_build_error(response, sizeof(response),
                            HTTP_BAD_REQUEST, "Only GET method is supported");
        if (write(client_socket, response, strlen(response)) < 0) {
            log_error("Failed to send response: %s", strerror(errno));
        }
        return;
    }

    /* パスチェック（ポインタと長さを使用） */
    if (request->uri_len < prefix_len ||
        strncmp(request->uri, calc_prefix, prefix_len) != 0) {
        response_build_error(response, sizeof(response),
                            HTTP_NOT_FOUND, "Not Found. Use: /calc?query=<num><op><num>");
        if (write(client_socket, response, strlen(response)) < 0) {
            log_error("Failed to send response: %s", strerror(errno));
        }
        return;
    }

    if (calculation_handle_endpoint(request, response, sizeof(response)) != 0) {
        log_error("Calculator endpoint failed for request");
    }
    bytes_written = write(client_socket, response, strlen(response));
    if (bytes_written < 0) {
        log_error("Failed to send response: %s", strerror(errno));
    }
}


/* =======================================================================
 * ネットワーク処理
 * ==================================================================== */

static int server_socket_create(int port) {
    int server_socket;
    struct sockaddr_in server_address;
    int opt = 1;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        log_exit("Socket creation failed: %s", strerror(errno));
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        close(server_socket);
        log_exit("Setsockopt failed: %s", strerror(errno));
    }

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);  /* localhost only */
    server_address.sin_port = htons(port);

    if (bind(server_socket, (struct sockaddr *)&server_address,
             sizeof(server_address)) < 0) {
        close(server_socket);
        log_exit("Bind failed: %s", strerror(errno));
    }

    if (listen(server_socket, MAX_CONNECTIONS) < 0) {
        close(server_socket);
        log_exit("Listen failed: %s", strerror(errno));
    }

    return server_socket;
}

static char *server_receive_request(int client_socket) {
    char *buffer = xmalloc(BUFFER_SIZE);
    ssize_t bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);

    if (bytes_read < 0) {
        log_error("Failed to read from client: %s", strerror(errno));
        free(buffer);
        return NULL;
    }
    if (bytes_read == 0) {
        free(buffer);
        return NULL;
    }
    buffer[bytes_read] = '\0';

    return buffer;
}

static void server_handle_client(int client_socket) {
    char *buffer;
    HTTPRequest *request;

    buffer = server_receive_request(client_socket);
    if (!buffer) {
        return;
    }

    request = request_create();
    if (request_parse(request, buffer) != 0) {
        char response[MAX_RESPONSE_SIZE];
        response_build_error(response, sizeof(response),
                            HTTP_BAD_REQUEST, "Invalid HTTP Request");
        if (write(client_socket, response, strlen(response)) < 0) {
            log_error("Failed to send response: %s", strerror(errno));
        }
        request_free(request);
        request = NULL;
        free(buffer);
        buffer = NULL;
        return;
    }

    server_handle_request(request, client_socket);

    request_free(request);
    request = NULL;
    free(buffer);
    buffer = NULL;
}


/* =======================================================================
 * シグナル処理
 * ==================================================================== */

static volatile sig_atomic_t is_shutdown_requested = 0;

static void signal_handle_shutdown(int signum) {
    (void)signum;
    is_shutdown_requested = 1;
}

static void server_signal_setup(void) {
    struct sigaction sa;

    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = signal_handle_shutdown;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;  /* accept() を EINTR で中断させる */

    if (sigaction(SIGINT, &sa, NULL) < 0) {
        log_exit("Failed to set SIGINT handler: %s", strerror(errno));
    }
    if (sigaction(SIGTERM, &sa, NULL) < 0) {
        log_exit("Failed to set SIGTERM handler: %s", strerror(errno));
    }
}


/* =======================================================================
 * メインループ
 * ==================================================================== */

void server_run(int port) {
    int listener_socket;
    int client_socket;
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);

    listener_socket = server_socket_create(port);
    server_signal_setup();
    log_info("Server started. Press Ctrl+C to shutdown gracefully.");

    while (!is_shutdown_requested) {
        client_socket = accept(listener_socket,
                                (struct sockaddr *)&client_address,
                                &client_address_length);
        if (client_socket < 0) {
            log_error("Accept failed: %s", strerror(errno));
            continue;
        }
        server_handle_client(client_socket);
        if (close(client_socket) < 0) {
            log_error("Failed to close client socket: %s", strerror(errno));
        }
    }

    log_info("Shutdown signal received. Closing server socket.");
    if (close(listener_socket) < 0) {
        log_error("Failed to close server socket: %s", strerror(errno));
    }
    log_info("Server shutdown complete.");
}
