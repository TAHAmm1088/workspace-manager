CXX ?= g++
SOURCES := $(wildcard src/*.cpp)
workspace: $(SOURCES) $(wildcard src/*.hpp)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++20 $(SOURCES) $(LDFLAGS)  -o $@
.PHONY: clean
clean:
	rm -f workspace

.PHONY: test
test: workspace
	python3 check.py
