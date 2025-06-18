# Compiler and flags
CC = gcc
CFLAGS = -c -Wall

# Targets
all: run

run: All_Function.o Project.o
	$(CC) All_Function.o Project.o -o run

All_Function.o: All_Function.c All_Function.h
	$(CC) $(CFLAGS) All_Function.c

Project.o: Project.c All_Function.h
	$(CC) $(CFLAGS) Project.c

clean:
	rm -f *.o run
