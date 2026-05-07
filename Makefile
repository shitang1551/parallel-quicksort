CC = gcc
CFLAGS = -Wall -Wextra -O2 -pthread -std=c99
LDFLAGS = -pthread -lm

TARGET = quicksort
SOURCES = src/main.c src/quicksort.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all run clean
