CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -pedantic

TARGET = s21_cat
SRC = s21_cat.c

$(TARGET): $(SRC) s21_cat.h
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET)

.PHONY: clean