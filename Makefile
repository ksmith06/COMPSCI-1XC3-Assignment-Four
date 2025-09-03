CC = gcc
CFLAGS = -Wall -Wextra

all: myDSlib

myDSlib : main.o myDSlib.o
	$(CC) -o $@ $(CFLAGS) $^

main.o : main.c myDSlib.h
	$(CC) -c $(CFLAGS) $^

myDSlib.o : myDSlib.c myDSlib.h
	$(CC) -c $(CFLAGS) $^ 

clean:
	rm *.o *.gch myDSlib