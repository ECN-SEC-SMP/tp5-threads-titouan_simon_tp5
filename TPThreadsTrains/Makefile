CXX = g++
CXXFLAGS = -std=c++11 -pthread -Wall
TARGET = trains

all: $(TARGET)

$(TARGET): main.cpp Controleur.hpp
	$(CXX) $(CXXFLAGS) main.cpp -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
