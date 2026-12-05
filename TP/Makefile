CC = gcc
CFLAGS = -Wall -std=c99 -pedantic -D_XOPEN_SOURCE=500 -D_DEFAULT_SOURCE

SERVER_SOURCES = new_server/server.c new_server/challengesHandler.c new_server/clientConnection.c
SERVER_HEADERS = new_server/challengesHandler.h new_server/clientConnection.h

all: new_server/server client/client

new_server/server: $(SERVER_SOURCES) $(SERVER_HEADERS)
	$(CC) $(CFLAGS) $(SERVER_SOURCES) -o $@

client/client: client/client.c
	$(CC) $(CFLAGS) $< -o $@

test: all
	sh test.sh

clean:
	rm -f new_server/server new_server/quine client/client

.PHONY: all test clean
