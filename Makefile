CC = gcc
TARGET = sed_simplified
SOURCES = main.c operations.c
OBJECTS = $(SOURCES:.c=.o)
CFLAGS = -Wall -Wextra -std=c11

ifeq ($(OS),Windows_NT)
TARGET := $(TARGET).exe
endif

.PHONY: all clean test
all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

$(OBJECTS): operations.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS)

test: all
	@set -e; \
	file=$$(mktemp); \
	trap 'rm -f "$$file"' EXIT; \
	printf 'aba\n\nend' > "$$file"; \
	./$(TARGET) "$$file" -r a aa; \
	printf 'aabaa\n\nend' | diff -u - "$$file"; \
	./$(TARGET) "$$file" -d end; \
	printf 'aabaa\n\n' | diff -u - "$$file"; \
	./$(TARGET) "$$file" -p '> '; \
	printf '> aabaa\n> \n' | diff -u - "$$file"; \
	./$(TARGET) "$$file" -s '!'; \
	printf '> aabaa!\n> !\n' | diff -u - "$$file"; \
	./$(TARGET) "$$file" -r '!' ''; \
	printf '> aabaa\n> \n' | diff -u - "$$file"; \
	if ./$(TARGET) "$$file" -d '' 2>/dev/null; then exit 1; fi; \
	printf '> aabaa\n> \n' | diff -u - "$$file"; \
	: > "$$file"; \
	./$(TARGET) "$$file" -p X; \
	test ! -s "$$file"; \
	echo "OK"
