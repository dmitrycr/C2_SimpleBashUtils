CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -pedantic

TARGET = s21_grep
SRC = s21_grep.c

$(TARGET): $(SRC) s21_grep.h
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET)

.PHONY: clean