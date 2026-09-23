CXX = g++
CXXFLAGS = -Wall -O3 -std=c++20
LIBS = -larmadillo

HEADERS = headers
SRC = src
OBJ = obj
BIN = bin

OBJS = $(OBJ)/main.o $(OBJ)/poly.o $(OBJ)/basis.o
TARGET = $(BIN)/main

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LIBS)

$(OBJ)/%.o: $(SRC)/%.cpp
	$(CXX) $(CXXFLAGS) $< -c -o $@

.PHONY: clean
clean:
	rm -f $(OBJS)
	rm -f $(TARGET)