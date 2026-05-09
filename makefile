# Compiler and flags
CC = gcc
CFLAGS = -Wall -Werror -ansi -pedantic -g
EXEC = escape

# Object files names
OBJ = main.o game.o linkedlist.o terminal.o newSleep.o random.o

# Default target
$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJ)

# Individual object files
main.o: main.c game.h terminal.h
	$(CC) $(CFLAGS) -c main.c

game.o: game.c game.h random.h terminal.h newSleep.h linkedlist.h
	$(CC) $(CFLAGS) -c game.c

linkedlist.o: linkedlist.c linkedlist.h
	$(CC) $(CFLAGS) -c linkedlist.c

terminal.o: terminal.c terminal.h
	$(CC) $(CFLAGS) -c terminal.c

newSleep.o: newSleep.c newSleep.h
	$(CC) $(CFLAGS) -c newSleep.c

random.o: random.c random.h
	$(CC) $(CFLAGS) -c random.c

# Clean 
clean:
	rm -f $(OBJ) $(EXEC)