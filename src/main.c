#include <stdlib.h>
#include "utils.h"
#include "server.h"

int main(int argc, char *argv[]) {
    int port_number;

    if (argc != 2) {
        log_exit("Missing required arguments.\nUsage: ./http_server <port_number>");
    }

    port_number = atoi(argv[1]);
    if (!(PORT_NUMBER_MIN <= port_number && port_number <= PORT_NUMBER_MAX)) {
        log_exit("Invalid port number: %s\nUsage: %d~%d", argv[1], PORT_NUMBER_MIN, PORT_NUMBER_MAX);
    }

    server_run(port_number);

    return EXIT_SUCCESS;
}
