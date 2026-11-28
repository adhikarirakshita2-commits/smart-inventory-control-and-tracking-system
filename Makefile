CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

all: inventory

inventory: inventory.c
	$(CC) $(CFLAGS) -o inventory inventory.c

run: inventory
	./inventory

# Replays the automated test scripts used to verify this program.
test: inventory
	./inventory < test_input_main.txt
	./inventory < test_input_edge.txt

clean:
	rm -f inventory
