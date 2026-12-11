CC = gcc
CFLAGS = -Wall -Wextra -std=c99

crashTech: main.o csv.o saisie.o annee.o annee_charge.o age.o avl.o crash.o
	$(CC) $(CFLAGS) -o crashTech main.o csv.o saisie.o annee.o annee_charge.o age.o avl.o crash.o

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o crashTech
