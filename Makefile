CC = gcc
EXEC = tema1
CFLAGS = -Wall -Wextra -std=c99 -g

build:
	$(CC) $(CFLAGS) -o $(EXEC) tema1.c

run:
	./$(EXEC)

clean:
	rm -f $(EXEC)