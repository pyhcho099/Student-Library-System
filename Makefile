CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = library
SRCS = main.c books.c students.c borrows.c fileio.c menus.c tui.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)
