CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

BUILD_DIR = build
TARGET = $(BUILD_DIR)/arena
SRCS = main.c arena.c
OBJS = $(SRCS:.c=$(BUILD_DIR)/%.o)
OBJS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRCS))

$(TARGET): $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: clean