CXX := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -Iinclude
TARGET := build/minidb
SRCS := $(wildcard src/*.cpp)
.PHONY: build run test clean

build: $(TARGET)

run: build
	./$(TARGET)

$(TARGET): $(SRCS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

test:
	@echo "No tests configured yet"

clean:
	rm -rf build
	
