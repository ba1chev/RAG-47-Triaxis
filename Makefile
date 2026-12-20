# compiling from the repo root so every "src/..." include resolves
CXX = clang++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Wpedantic -I.
DEPFLAGS = -MMD -MP

# keeping every build output inside one ignored directory
BUILD_DIR = build
TARGET = $(BUILD_DIR)/triaxis

# collecting every source file and mirroring the src tree for the objects
SOURCES = $(shell find src -name '*.cpp')
OBJECTS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)
DEPENDENCIES = $(OBJECTS:.o=.d)

# choosing the config and the computation for make run
CONFIG = configs/chain.txt
COMPUTATION = 2

.PHONY: all run clean

all: $(TARGET)

# linking all objects into the program
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# compiling one source file and recording the headers it depends on
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

# running the pipeline with the chosen config and computation
run: $(TARGET)
	./$(TARGET) $(CONFIG) $(COMPUTATION)

# removing every build output
clean:
	rm -rf $(BUILD_DIR)

# rebuilding the objects whose headers changed
-include $(DEPENDENCIES)
