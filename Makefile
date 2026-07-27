#compiler and flags
CC = gcc #compiler to use
CFLAGS = -Wall -Wextra #compiler flags -Wall: show common warnings

#Files
SRC = myShell.c #your source file
OBJ = myShell.o #the name of object file after compiling
TARGET = myShell #name of the final executable program that you'll run

#Default rule: build the program
#when you make it will build all the others that TARGET depends on
all: $(TARGET)

#link object file into executable
#if obj file doesnt exist recompile it
#basically saying gcc shel.o -o shell
$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

#compile .c into .o
#basically saying gcc -Wall -Wextra -c myShell.c -o myShell.o
$(OBJ): $(SRC)
	$(CC) $(CFLAGS) -c $(SRC) -o $(OBJ)

#deletes the compiled files so we can start fresh
clean:
	rm -f $(OBJ) $(TARGET)
