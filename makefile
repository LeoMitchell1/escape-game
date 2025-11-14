
CC = gcc
CFLAGS = -Wall -ansi -pedantic
OBJ = main.o game.o display.o fileio.o color.o terminal.o linkedlist.o
EXEC = escape


$(EXEC) : $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)

main.o : main.c main.h game.h
	$(CC) $(CFLAGS) main.c -c

game.o : game.c game.h display.h fileio.h terminal.h linkedlist.h
	$(CC) $(CFLAGS) game.c -c

display.o : display.c display.h color.h
	$(CC) $(CFLAGS) display.c -c

fileio.o : fileio.c fileio.h
	$(CC) $(CFLAGS) fileio.c -c

color.o : color.c color.h
	$(CC) $(CFLAGS) color.c -c

terminal.o : terminal.c terminal.h
	$(CC) $(CFLAGS) terminal.c -c

linkedlist.o : linkedlist.c linkedlist.h
	$(CC) $(CFLAGS) linkedlist.c -c

clean :
	rm -f $(EXEC) $(OBJ)
