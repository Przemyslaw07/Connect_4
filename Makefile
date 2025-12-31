# Compiler and flags
CXX      := g++
CXXFLAGS := -Wall -Wextra -pedantic -std=c++20 -g
LDFLAGS  :=

# Detect OS
ifeq ($(OS),Windows_NT)
	RM := del /Q
	TARGET := app.exe
	RUN := $(TARGET)
else
	RM := rm -f
	TARGET := app
	RUN := ./$(TARGET)
endif

# Sources and objects
SRCS := board.cpp player.cpp app.cpp main.cpp terminalController.cpp c4string.cpp colors.cpp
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
	$(RUN)

# Clean build artifacts
clean:
	@echo Cleaning build files...
	$(RM) $(OBJS) $(TARGET)
	@echo Clean complete.

# Force rebuild
rebuild: clean all