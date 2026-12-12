
CXX := g++

TARGET := build/game-build

# SDL3 dependencies
PKGS := sdl3 sdl3-image sdl3-ttf

# Include paths and compiler flags
CPPFLAGS := -Iinclude $(shell pkg-config --cflags $(PKGS))

# C++ optimization flags
CXXFLAGS := -std=c++20 \
            -O3 \
            -march=native \
            -flto \
            -DNDEBUG \
            -Wall \
            -Wextra

# Linker flags
LDFLAGS := -flto
LDLIBS := $(shell pkg-config --libs $(PKGS))

# Automatically find source files
SRC := $(shell find src -type f -name '*.cpp')

# Generate object and dependency file paths
OBJ := $(patsubst src/%.cpp,build/%.o,$(SRC))
DEP := $(OBJ:.o=.d)

# Targets
.PHONY: all clean run rebuild

all: $(TARGET)

clear:
	clear

dump: clear
	./dump.sh

# Link executable
$(TARGET): $(OBJ)
	@mkdir -p $(@D)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS) $(LDLIBS)

# Compile source files
build/%.o: src/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

# Run executable
run: all
	./$(TARGET)

# Clean build files
clean:
	rm -rf build

# Rebuild everything
rebuild: clear clean all run

# Include generated dependencies
-include $(DEP)
