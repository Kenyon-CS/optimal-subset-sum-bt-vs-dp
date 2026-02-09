CXX = g++
CXXFLAGS = -std=c++17 -O3 -g -Wall -Wextra -pedantic
LDFLAGS =

BIN_DIR = bin
BUILD_DIR = build

SRCS = src/main.cpp src/dp_solver.cpp src/bt_solver.cpp
OBJS = $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))

TARGET = $(BIN_DIR)/subset_bench

all: $(TARGET)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: src/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TARGET): | $(BIN_DIR) $(BUILD_DIR) $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@ $(LDFLAGS)

run: all
	./$(TARGET) --size 26 --tests 200 --maxval 100 --seed 1

clean:
	rm -rf $(BIN_DIR) $(BUILD_DIR)

.PHONY: all run clean
