CXX      ?= g++
CXXFLAGS ?= -std=c++11 -O2 -Wall -Wextra -pedantic
CPPFLAGS += -Iinclude

ifeq ($(OS),Windows_NT)
    EXE := .exe
    RM_BUILD = if exist build rmdir /s /q build
else
    EXE :=
    RM_BUILD = rm -rf build
endif

HEDEF     := build/labirent$(EXE)
KAYNAKLAR := $(wildcard src/*.cpp)
NESNELER  := $(patsubst src/%.cpp,build/%.o,$(KAYNAKLAR))

.PHONY: all run clean

all: $(HEDEF)

$(HEDEF): $(NESNELER)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: src/%.cpp $(wildcard include/*.hpp) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build:
	mkdir build

run: $(HEDEF)
	./$(HEDEF) $(ARGS)

clean:
	$(RM_BUILD)
