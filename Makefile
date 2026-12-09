CC = gcc
CFLAGS = -Wall -Wextra -std=c99

crashTech: main.o csv.o saisie.o annee.o annee_charge.o
	$(CC) $(CFLAGS) -o crashTech main.o csv.o saisie.o annee.o annee_charge.o

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o crashTech
