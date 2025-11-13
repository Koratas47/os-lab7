CC=gcc
CFLAGS=-Wall -O2 -pthread

SRC1=src/integral_threads.c
BIN1=bin/integral_threads

SRC2=src/rwlock_threads.c
BIN2=bin/rwlock_threads

all: $(BIN1) $(BIN2)

$(BIN1): $(SRC1)
	$(CC) $(CFLAGS) $< -o $@

$(BIN2): $(SRC2)
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BIN1) $(BIN2)
