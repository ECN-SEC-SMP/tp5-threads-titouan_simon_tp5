CXX = g++
CXXFLAGS = -std=c++11 -pthread -Wall
TARGET = lecteurs_ecrivains

all: $(TARGET)

$(TARGET): main.cpp Semaphore.hpp
	$(CXX) $(CXXFLAGS) main.cpp -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
