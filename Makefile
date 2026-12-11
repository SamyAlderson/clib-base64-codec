CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -Iinclude
SRC = src/base64_codec.c
TEST = tests/test_base64_codec.c
BIN = build/test_base64_codec

.PHONY: all test clean

all: test

test: $(BIN)
	./$(BIN)

$(BIN): $(SRC) $(TEST) include/base64_codec.h
	@mkdir -p build
	$(CC) $(CFLAGS) $(SRC) $(TEST) -o $(BIN)

clean:
	rm -rf build
