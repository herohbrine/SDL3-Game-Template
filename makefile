
CXX = g++
PKG_CONFIG = pkg-config

TARGET = build/game-build

# SDL libraries
SDL_PACKAGES = sdl3 sdl3-ttf sdl3-image

# Compiler settings
CXXFLAGS = -std=c++20 -Wall -Wextra -O2
CPPFLAGS = -Iinclude $(shell $(PKG_CONFIG) --cflags $(SDL_PACKAGES))
LDFLAGS = $(shell $(PKG_CONFIG) --libs $(SDL_PACKAGES))

# Find every cpp file recursively
SRC = $(shell find src -type f -name '*.cpp')

# Generate object files inside build/
OBJ = $(patsubst src/%.cpp,build/%.o,$(SRC))
DEP = $(OBJ:.o=.d)

.DEFAULT_GOAL := all

.PHONY: all clean run dump rebuild

# Default build
all: $(TARGET)

# Link executable
$(TARGET): $(OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

# Compile source files
build/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

# Include automatically generated header dependencies
-include $(DEP)

# Run executable
run: $(TARGET)
	./$(TARGET)

# Remove build directory
clean:
	rm -rf build

# Clean, rebuild, and run
rebuild:
	clear
	$(MAKE) clean
	$(MAKE) all
	$(MAKE) run

# Dump source files
dump:
	clear
	./dump.sh
