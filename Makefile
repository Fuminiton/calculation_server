CC           = gcc
CFLAGS       = -Wall -Wextra -pedantic -std=c11 \
               -D_POSIX_C_SOURCE=200809L \
               -Iinclude
CLIENT_CFLAGS = -Wall -Wextra -std=c11 -D_DEFAULT_SOURCE
TARGET       = http_server
CLIENT       = http_client

SRCS = src/main.c \
       src/utils/utils.c \
       src/core/http_request.c \
       src/core/http_response.c \
       src/core/calculation.c \
       src/core/server.c

OBJS = $(SRCS:.c=.o)

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(CLIENT): tests/client.c
	$(CC) $(CLIENT_CFLAGS) -o $@ $<

test: all $(CLIENT)
	bash tests/test.sh

clean:
	rm -f $(OBJS) $(TARGET) $(CLIENT)
