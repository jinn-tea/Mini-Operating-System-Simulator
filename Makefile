# Makefile for Mini OS Simulator
# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -pthread -Wall -Wextra -O2

# Target executable
TARGET = os_simulator

# Source files
SOURCES = main.cpp process.cpp scheduler.cpp producer_consumer.cpp banker.cpp

# Object files
OBJECTS = $(SOURCES:.cpp=.o)

# Header files
HEADERS = process.h scheduler.h producer_consumer.h banker.h

# Default target
all: $(TARGET)

# Build executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)
	@echo "Build successful! Run ./$(TARGET) to start the simulator."

# Compile source files to object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET)
	@echo "Clean complete."

# Rebuild
rebuild: clean all

# Help
help:
	@echo "Mini OS Simulator Makefile"
	@echo "Usage: make [target]"
	@echo ""
	@echo "Targets:"
	@echo "  all     - Build the simulator (default)"
	@echo "  clean   - Remove build artifacts"
	@echo "  rebuild - Clean and rebuild"
	@echo "  help    - Show this help message"

.PHONY: all clean rebuild help
