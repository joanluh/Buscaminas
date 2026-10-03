CC = gcc
CFLAGS = -Wall -Wextra -std=c23
SRC = Window.c Logic.c Events.c ClickOperatorButtons.c Debug.c
TARGET = minas.exe

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	del $(TARGET)