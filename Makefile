CC ?= cc
CFLAGS ?= -O2
CFLAGS += -std=c99 -Wall -Wextra -Werror -pedantic
CPPFLAGS += -I. -Isrc

BUILD := build
BIN_DIR := bin
TARGET := $(BIN_DIR)/krr-read
OBJS := $(BUILD)/ringbuf.o $(BUILD)/utils.o
TEST_BIN := $(BUILD)/test_ringbuf
TEST_OBJS := $(BUILD)/test_ringbuf.o $(BUILD)/ringbuf.o

.PHONY: all test unit cli clean

all: $(TARGET)

$(TARGET): $(BUILD)/main.o $(OBJS) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(BUILD)/main.o $(OBJS)

$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

$(BUILD)/main.o: src/main.c src/ringbuf.h src/utils.h config.h | $(BUILD)
$(BUILD)/ringbuf.o: src/ringbuf.c src/ringbuf.h | $(BUILD)
$(BUILD)/utils.o: src/utils.c src/utils.h | $(BUILD)

$(TEST_BIN): $(TEST_OBJS) | $(BUILD)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(TEST_OBJS)

$(BUILD)/test_ringbuf.o: tests/test_ringbuf.c src/ringbuf.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

$(BUILD) $(BIN_DIR):
	mkdir -p $@

test: unit cli

unit: $(TEST_BIN)
	./$(TEST_BIN)

cli: $(TARGET)
	sh tests/test_cli.sh

clean:
	rm -rf $(BUILD) $(BIN_DIR)
