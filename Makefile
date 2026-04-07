CC = gcc

CFLAGS_DEBUG = -g -ggdb -std=c11 -pedantic -Wall -Wextra -pthread -Iinclude
CFLAGS_RELEASE = -std=c11 -pedantic -Wall -Wextra -Werror -O2 -pthread -Iinclude

SRC = $(wildcard src/*.c)
OBJ_DEBUG = $(patsubst src/%.c, build/debug/%.o, $(SRC))
OBJ_RELEASE = $(patsubst src/%.c, build/release/%.o, $(SRC))

TARGET = lab05

MODE ?= debug

ifeq ($(MODE),debug)
    BUILD_DIR = build/debug
    CFLAGS = $(CFLAGS_DEBUG)
    OBJ = $(OBJ_DEBUG)
else
    BUILD_DIR = build/release
    CFLAGS = $(CFLAGS_RELEASE)
    OBJ = $(OBJ_RELEASE)
endif

BIN = $(BUILD_DIR)/$(TARGET)

all: $(BIN)

$(BIN): $(OBJ)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

build/debug/%.o: src/%.c
	@mkdir -p build/debug
	$(CC) $(CFLAGS_DEBUG) -c $< -o $@

build/release/%.o: src/%.c
	@mkdir -p build/release
	$(CC) $(CFLAGS_RELEASE) -c $< -o $@

clean:
	rm -rf build/debug build/release

rebuild: clean all

.PHONY: all clean rebuild