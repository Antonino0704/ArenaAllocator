CC = gcc
AR = ar
CFLAGS = -Wall -Wextra -std=c99
CPPFLAGS  = -Iinclude

SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
TARGET = main

SRCS = $(wildcard $(SRC_DIR)/*.c)
HDRS = $(wildcard $(INC_DIR)/*.h)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
LIBOBJ = $(filter-out $(BUILD_DIR)/main.o, $(OBJS))
LIB = libArenaAllocator.a
PKG = linux-arm64.tar.gz

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR) $(TARGET) $(PKG) $(LIB)

run: all
	./$(TARGET)

valgrid: all
	valgrind --leak-check=yes ./$(TARGET)

format:
	clang-format -i -style=google $(SRCS) $(HDRS) 

$(LIB): $(LIBOBJ)
	$(AR) rcs $@ $^

package: $(LIB) $(HDRS)
	tar -czvf $(PKG) $(HDRS) $(LIB)

.PHONY: all clean run valgrid format package 
