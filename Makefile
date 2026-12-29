CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Isrc/ds -Isrc/core -Isrc/ui $(shell wx-config --cxxflags)
LDFLAGS  := $(shell wx-config --libs)

UI_SRCS  := $(wildcard src/ui/*.cpp)
TARGET   := bloodbridge

all: $(TARGET)

$(TARGET): $(UI_SRCS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

benchmark: tests/benchmark.cpp
	$(CXX) -std=c++17 -O2 -Isrc/ds -Isrc/core $< -o benchmark_runner
	./benchmark_runner

clean:
	rm -f $(TARGET) benchmark_runner
