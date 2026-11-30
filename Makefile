CC = gcc
CFLAGS = -Wall -Wextra -std=c99

test_csv: src/csv.c src/test_csv.c
	$(CC) $(CFLAGS) -o test_csv src/csv.c src/test_csv.c

clean:
	rm -f *.o test_csv crashTech
