CC  = gcc
CXX = g++

CFLAGS   = -Wall -Wextra -g -O3 -I$(SRC_DIR)
CXXFLAGS = -Wall -Wextra -g -O3 -I$(SRC_DIR) -std=c++17

SRC_DIR = src
BUILD = build
BUILD_DIR_C = $(BUILD)/c
BUILD_DIR_CPP = $(BUILD)/cpp

SRCS_C   = $(wildcard $(SRC_DIR)/*.c)
SRCS_CPP = $(wildcard $(SRC_DIR)/*.cpp)

OBJS_C   = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR_C)/%.o, $(SRCS_C))
OBJS_CPP = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR_CPP)/%.o, $(SRCS_CPP))

TARGETS_C   = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR_C)/%, $(SRCS_C))
TARGETS_CPP = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR_CPP)/%, $(SRCS_CPP))

TARGETS = $(TARGETS_C) $(TARGETS_CPP)

DEPS = $(SRC_DIR)/vec2.h $(SRC_DIR)/vec4.h $(SRC_DIR)/helper.h

.PHONY: all clean run debug

all: $(TARGETS)

# C
$(BUILD_DIR_C)/%: $(BUILD_DIR_C)/%.o
	@mkdir -p $(BUILD_DIR_C)
	@echo "Linking C Target: $@"
	$(CC) $(CFLAGS) -o $@ $< -lm

$(BUILD_DIR_C)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "Compiling C Source: $<"
	$(CC) $(CFLAGS) -c $< -o $@

# C++
$(BUILD_DIR_CPP)/%: $(BUILD_DIR_CPP)/%.o
	@mkdir -p $(BUILD_DIR_CPP)
	@echo "Linking C++ Target: $@"
	$(CXX) $(CXXFLAGS) -o $@ $< -lm

$(BUILD_DIR_CPP)/%.o: $(SRC_DIR)/%.cpp $(DEPS)
	@mkdir -p $(dir $@)
	@echo "Compiling C++ Source: $<"
	$(CXX) $(CXXFLAGS) -c $< -o $@

run:
ifdef arg
	@if [ -f $(BUILD_DIR_C)/$(arg) ]; then \
		echo "Running C program: $(arg)"; \
		./$(BUILD_DIR_C)/$(arg) $(args); \
	elif [ -f $(BUILD_DIR_CPP)/$(arg) ]; then \
		echo "Running C++ program: $(arg)"; \
		./$(BUILD_DIR_CPP)/$(arg) $(args); \
	else \
		echo "Error: Target '$(arg)' not found in build/c or build/cpp"; \
	fi
else
	@echo "Usage: make run arg=target_name [args=\"arguments\"]"
	@echo "--- C Targets ---"
	@if [ -d $(BUILD_DIR_C) ]; then ls $(BUILD_DIR_C) | grep -v "\.o"; fi
	@echo "--- C++ Targets ---"
	@if [ -d $(BUILD_DIR_CPP) ]; then ls $(BUILD_DIR_CPP) | grep -v "\.o"; fi
endif

clean:
	rm -rf $(BUILD)

debug:
	@echo "C Source files found: $(SRCS_C)"
	@echo "C++ Source files found: $(SRCS_CPP)"
	@echo "Header files found: $(DEPS)"
	@echo "Targets to build:   $(TARGETS)"
