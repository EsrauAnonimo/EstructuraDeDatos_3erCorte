CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET   = EV_LG
SRC      = EV_LG.cpp

all: build

build:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: build
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o

.PHONY: all build run clean