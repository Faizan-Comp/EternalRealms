# Eternal Realms Makefile
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)
OUT = eternal_realms

all: $(OUT)

$(OUT): $(OBJ)
	$(CC) $(OBJ) -o $(OUT) -lm

clean:
	rm -f $(OBJ) $(OUT)
