# compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall

# target
TARGET = matrices
SRC = matrices.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
ifeq ($(OS),Windows_NT)
	-del /f $(TARGET).exe
else
	-rm -f $(TARGET)
endif