CC = gcc
AR = AR
CFLAGS = -Wall -Wextra -std=c99
CPPFLAGS  = -Iinclude

SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
TARGET = main

SRCS = $(wildcard $(SRC_DIR)/*.c)
HDRS = $(wildcard $(INC_DIR)/*.h)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

run: all
	./$(TARGET)

valgrid: all
	valgrind --leak-check=yes ./$(TARGET)

format:
	clang-format -i -style=google $(SRCS) $(HDRS) 

.PHONY: all clean run valgrid format