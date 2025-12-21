CXX = g++
CXXFLAGS = -std=c++11 -pthread -Wall -Wextra
TARGET = neural_network

# Source files - split by team member contributions
SOURCES = main.cpp utils.cpp input_layer.cpp hidden_layer.cpp output_layer.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.cpp neural_network.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS) output.txt

.PHONY: all clean

