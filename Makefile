.PHONY: all

CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -nostdlib -fno-stack-protector \
		 -Os -no-pie -fno-builtin -s -Wl,--build-id=none -Wconversion  \
		 -Wl,-z,norelro -fno-asynchronous-unwind-tables -fno-exceptions

all:
	$(CC) $(CFLAGS) utils.s  main.c -o tic-tac-toe
