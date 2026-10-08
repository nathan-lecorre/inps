CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -O3 -std=c++20
LIBS = -larmadillo -lblas -llapack

OBJS = $(OBJ)/poly.o $(OBJ)/basis.o
TARGET_TEST_POLY = $(BIN)/testPoly
TARGET_TEST_BASIS = $(BIN)/testBasis

HEADERS = ../headers
SRC = ../src
OBJ = ../obj
BIN = ../bin
TESTS = tests

all: $(TARGET_TEST_POLY) $(TARGET_TEST_BASIS)

%.cpp: %.h
	cxxtestgen --error-printer -o $@ $<

$(OBJ)/%.o: %.cpp
	$(CXX) $(CXXFLAGS) $< -c -o $@

$(TARGET_TEST_POLY): $(OBJ)/testPoly.o $(OBJ)/poly.o
	$(CXX) $(LDFLAGS) $^ -o $@ $(LIBS)

$(TARGET_TEST_BASIS): $(OBJ)/testBasis.o $(OBJ)/basis.o $(OBJ)/poly.o
	$(CXX) $(LDFLAGS) $^ -o $@ $(LIBS)