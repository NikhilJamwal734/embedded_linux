# Makefile to build program1 and program2

# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall

# Default target to build both programs
all: program1 program2

# Target: program1 (uses pthread)
program1: program1.c
	$(CC) $(CFLAGS) -o program1 program1.c -lpthread

# Target: program2 (basic C program)
program2: program2.c
	$(CC) $(CFLAGS) -o program2 program2.c

# Clean up build artifacts and FIFO
clean:
	rm -f program1 program2 myfifo
