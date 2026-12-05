CC = gcc
CFLAGS = -Wall -Wextra -std=c99

crashTech: main.o csv.o saisie.o
	$(CC) $(CFLAGS) -o crashTech main.o csv.o saisie.o

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o crashTech
