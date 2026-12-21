CXX ?= g++
CXXFLAGS ?= -O2 -std=c++17 -Wall -Wextra
EXAMPLES := $(patsubst Homework/%,build/%,$(wildcard Homework/HW??))

.PHONY: all check demo
all: $(EXAMPLES)

build:
	mkdir -p $@

# Each exercise has its own main and may reuse class names from earlier weeks.
.SECONDEXPANSION:
build/HW%: $$(wildcard Homework/HW$$*/*.cpp Homework/HW$$*/*.h*) | build
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@

check: all build/spreads build/payoffs
	./build/spreads
	./build/payoffs
	python3 tests/check.py

demo:
	$(MAKE) -C TeamProject demo

# HW04 and HW05 have distinct versions of Option05.h. Test them separately.
build/spreads: tests/spreads.cpp $(filter-out %/Homework04.cpp,$(wildcard Homework/HW04/*.cpp Homework/HW04/*.h)) | build
	$(CXX) $(CXXFLAGS) -IHomework/HW04 $(filter %.cpp,$^) -o $@

build/payoffs: tests/payoffs.cpp $(filter-out %/Homework05.cpp,$(wildcard Homework/HW05/*.cpp Homework/HW05/*.h)) | build
	$(CXX) $(CXXFLAGS) -IHomework/HW05 $(filter %.cpp,$^) -o $@
