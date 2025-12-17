# Compiler and flags
CXX      := g++
CXXFLAGS := -Wall -Wextra -pedantic -std=c++20 -g
LDFLAGS  :=

# Target
TARGET := app.exe

# Sources and objects
SRCS := board.cpp player.cpp app.cpp main.cpp inputController.cpp
OBJS := $(SRCS:.cpp=.o)

# Default rule
all: $(TARGET)

# Link step
$(TARGET): $(OBJS)
	@echo Linking $(TARGET)...
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)
	@echo Build successful.

# Compile step
%.o: %.cpp
	@echo Compiling $<...
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the program
run: $(TARGET)
	@echo Running $(TARGET)...
	./$(TARGET)

# Clean build artifacts
clean:
	@echo Cleaning build files...
	del /Q $(OBJS) $(TARGET)
	@echo Clean complete.

# Force rebuild
rebuild: clean all