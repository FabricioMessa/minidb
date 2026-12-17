CXX := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -Iinclude
TARGET := build/minidb
SRCS := $(wildcard src/*.cpp)
GTEST_DIR := /opt/homebrew/opt/googletest
LIB_SRCS := $(filter-out src/main.cpp, $(SRCS))
TEST_SRCS := $(wildcard tests/*.cpp)
TEST_TARGET := build/minidb_tests
.PHONY: build run test clean

build: $(TARGET)

run: build
	./$(TARGET)

$(TARGET): $(SRCS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

test:
	mkdir -p build
	$(CXX) $(CXXFLAGS) -isystem $(GTEST_DIR)/include $(LIB_SRCS) $(TEST_SRCS) -L$(GTEST_DIR)/lib -lgtest -lgtest_main -o $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -rf build
	
