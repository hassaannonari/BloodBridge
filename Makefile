CXX      := g++
CXXFLAGS := -std=c++17 -Wall -O2 $(shell wx-config --cxxflags)
LDFLAGS  := $(shell wx-config --libs)

TARGET   := bloodbridge.exe
SRC      := src/main.cpp

all: $(TARGET)

$(TARGET): $(SRC) src/ui/MainFrame.h src/ui/MapPanel.h src/core/BloodBankManager.h src/core/FileStorage.h
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: all
	mkdir -p data
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean