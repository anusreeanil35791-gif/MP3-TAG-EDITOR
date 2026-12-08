
CC = gcc
CFLAGS = -Wall -Wextra
TARGET = mp3_editor

SRC = mp3_main.c functions.c mp3_view.c mp3_edit.c

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o
