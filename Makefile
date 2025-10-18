CC = g++
CFLAGS = -Wall -Wextra -Iinclude
SRC = src/main.cpp src/todo.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = todo-cli

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) -o $@ $^

%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean