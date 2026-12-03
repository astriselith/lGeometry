SHELL    := /bin/bash
CXX      := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -Isrc -I../Math/src
AR       := ar
ARFLAGS  := rcs

SRC_DIR  := src
BUILD    := build
LIB      := $(BUILD)/libgeometry.a
TEST     := $(BUILD)/test

MATH_DIR := ../Math/build
MATH_LIB := $(MATH_DIR)/libmath.a

SRCS     := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS     := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD)/%.o,$(SRCS))
DEPS     := $(OBJS:.o=.d)

.PHONY: all clean test run math

all: math $(LIB)

math:
	@$(MAKE) -C ../Math all

$(LIB): $(OBJS)
	@mkdir -p $(@D)
	$(AR) $(ARFLAGS) $@ $^

$(BUILD)/%.o: $(SRC_DIR)/%.cpp | math
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(TEST): main.cpp $(LIB) | math
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) main.cpp \
	       -L$(BUILD) -lgeometry \
	       -L$(MATH_DIR) -lmath \
	       -o $@

test: $(TEST)
	./$(TEST)

run: test

clean:
	rm -rf $(BUILD)

-include $(DEPS)