CC = gcc
CFLAGS = -Wall -Wextra -std=c11
OBJ = main.o talia.o logika.o interfejs.o

blackjack: $(OBJ)
	$(CC) $(CFLAGS) -o blackjack $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o blackjack
