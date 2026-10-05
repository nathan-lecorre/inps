CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -O3 -std=c++20
LIBS = -larmadillo -lblas

HEADERS = headers
SRC = src
OBJ = obj
BIN = bin
TESTS = $(SRC)

OBJS = $(OBJ)/main.o $(OBJ)/poly.o $(OBJ)/basis.o
TARGET = $(BIN)/main
TARGET_TEST_POLY = $(BIN)/testPoly
TARGET_TEST_BASIS = $(BIN)/testBasis

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LIBS)

$(TARGET_TEST_POLY): $(OBJ)/testPoly.o $(OBJ)/poly.o
	$(CXX) $(LDFLAGS) $^ -o $@ $(LIBS)

$(TARGET_TEST_BASIS): $(OBJ)/testBasis.o $(OBJ)/basis.o $(OBJ)/poly.o
	$(CXX) $(LDFLAGS) $^ -o $@ $(LIBS)

$(OBJ)/%.o: $(SRC)/%.cpp
	$(CXX) $(CXXFLAGS) $< -c -o $@ 

tests: $(TARGET_TEST_POLY) $(TARGET_TEST_BASIS)

$(TESTS)/test%.cpp: $(HEADERS)/test%.h
	cxxtestgen --error-printer -o $@ $<

.PHONY: all clean tests
clean:
	rm -f $(OBJ)/*
	rm -f $(TARGET)
	rm -f $(TARGET_TEST_BASIS)
	rm -f $(TARGET_TEST_POLY)
	rm -f $(TESTS)/test*.cpp