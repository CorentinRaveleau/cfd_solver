#Compiler
COMPILER = g++

# Compiler flags
COMPILER_FLAGS = -Wall -Wextra -std=c++17 -Iheaders

# Executable name
TARGET = main

# Source files
SRC = src/main.cpp src/Mesh2D.cpp src/ScalarField2D.cpp src/VectorField2D.cpp

# Build rule
$(TARGET): $(SRC)
	$(COMPILER) $(COMPILER_FLAGS) $(SRC) -o $(TARGET)

# Clean rule
clean:
	rm -f $(TARGET)
