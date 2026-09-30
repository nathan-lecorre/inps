CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -O3 -std=c++20
LIBS = -larmadillo

HEADERS = headers
SRC = src
OBJ = obj
BIN = bin
TESTS = $(SRC)/tests

OBJS = $(OBJ)/main.o $(OBJ)/poly.o $(OBJ)/basis.o
TARGET = $(BIN)/main

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LIBS)

$(OBJ)/%.o: $(SRC)/%.cpp
	$(CXX) $(CXXFLAGS) $< -c -o $@

tests: 
	cxxtestgen --error-printer -o $(TESTS)/testPoly.cpp $(HEADERS)/testPoly.h 
	$(CXX) $(CXXFLAGS) -c $(TESTS)/testPoly.cpp -o $(OBJ)/testPoly.o 
	$(CXX) $(OBJ)/testPoly.o $(OBJ)/poly.o -o $(BIN)/testPoly 
	cxxtestgen --error-printer -o $(TESTS)/testBasis.cpp $(HEADERS)/testBasis.h 
	$(CXX) $(CXXFLAGS) -c $(TESTS)/testBasis.cpp -o $(OBJ)/testBasis.o 
	$(CXX) $(OBJ)/testBasis.o $(OBJ)/basis.o $(OBJ)/poly.o -o $(BIN)/testBasis 

.PHONY: clean tests
clean:
	rm -f $(OBJS)
	rm -f $(TARGET)
	rm -f $(TESTS)/*.cpp