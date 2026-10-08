CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -O3 -std=c++20
LIBS = -larmadillo -lblas -llapack

HEADERS = headers
SRC = src
OBJ = obj
BIN = bin
TESTS = tests

OBJS = $(OBJ)/main.o $(OBJ)/poly.o $(OBJ)/basis.o
OBJS_TESTS = $(OBJ)/poly.o $(OBJ)/basis.o
TARGET = $(BIN)/main

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LIBS)

$(OBJ)/%.o: $(SRC)/%.cpp
	$(CXX) $(CXXFLAGS) $< -c -o $@

tests: $(OBJS_TESTS)
	make -C $(TESTS)

.PHONY: all clean tests
clean:
	rm -f $(OBJ)/*
	rm -f $(BIN)/*