CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
ASAN_FLAGS = -fsanitize=address,undefined

SRCS = src/main.c src/cpu.c src/decode.c src/execute.c src/memory.c src/cache.c
HEADERS = src/*.h tests/*.h

all: simulator

simulator: $(SRCS) $(HEADERS)
	$(CC) $(CFLAGS) -o simulator $(SRCS)

asan: $(SRCS) $(HEADERS)
	$(CC) $(CFLAGS) $(ASAN_FLAGS) -o simulator_asan $(SRCS)

test: simulator
	./simulator

test-asan: asan
	./simulator_asan

clean:
	rm -f simulator simulator_asan

.PHONY: all test test-asan clean
