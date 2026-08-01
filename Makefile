CC     ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -g

.PHONY: all run asan clean

all: demo

demo: main.c list_singly.c list_singly.h
	$(CC) $(CFLAGS) main.c list_singly.c -o demo

run: demo
	./demo

# Same demo, rebuilt with the address and undefined behaviour sanitizers.
asan: clean
	$(CC) $(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer \
		main.c list_singly.c -o demo
	./demo

clean:
	rm -f demo
	rm -rf demo.dSYM
