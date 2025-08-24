# Simple Makefile for Command Registration Sandbox

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
TARGET = sandbox
SRCDIR = src
EXAMPLEDIR = examples
INCLUDEDIR = include

# Source files
SOURCES = main.c \
          $(SRCDIR)/command_system.c \
          $(EXAMPLEDIR)/led_example.c \
          $(EXAMPLEDIR)/motor_example.c

# Object files
OBJECTS = $(SOURCES:.c=.o)

# Default target
all: $(TARGET)

# Build the main executable
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "Build complete! Run with: ./$(TARGET)"

# Compile source files
%.o: %.c
	$(CC) $(CFLAGS) -I$(INCLUDEDIR) -c $< -o $@

# Clean build files
clean:
	del /Q $(OBJECTS) $(TARGET).exe 2>nul || echo "No files to clean"
	@echo "Clean complete!"

# Install/run target
run: $(TARGET)
	./$(TARGET).exe

# Show help
help:
	@echo "Available targets:"
	@echo "  all     - Build the sandbox executable"
	@echo "  clean   - Remove build files"
	@echo "  run     - Build and run the sandbox"
	@echo "  help    - Show this help"

# Development targets
debug: CFLAGS += -DDEBUG -O0
debug: $(TARGET)

release: CFLAGS += -O2 -DNDEBUG
release: $(TARGET)

.PHONY: all clean run help debug release
