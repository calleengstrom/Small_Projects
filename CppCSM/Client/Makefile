CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Iinclude
LDFLAGS ?=
LDLIBS ?= -lws2_32

TARGET := client.exe
SRC := $(wildcard src/*.cpp)
OBJ := $(patsubst src/%.cpp,build/%.o,$(SRC))
MKDIR_P = mkdir -p build
RM_RF = rm -rf build
RM_F = rm -f $(TARGET)
RUN = ./$(TARGET)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS) $(LDLIBS)

build/%.o: src/%.cpp
	@$(MKDIR_P)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	$(RUN)

clean:
	$(RM_RF)
	$(RM_F)
