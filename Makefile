CC = gcc
CFLAGS = -Wall -Wextra -std=c23 -Iinclude
vpath %.c src src/ui src/logic src/debug src/std
SRC = src/ui/Window.c src/logic/Logic.c src/logic/Events.c src/logic/ClickOperatorButtons.c src/debug/Debug.c src/std/arrays.c
OBJ = $(patsubst %.c,obj/%.o,$(notdir $(SRC)))
TARGET = minas.exe

all: $(TARGET)

obj/%.o: %.c
	@if not exist obj mkdir obj
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

clean:
	-@if exist obj rmdir /S /Q obj
	-@if exist $(TARGET) del /Q $(TARGET)

print:
	@echo OBJ = $(OBJ)