CXX ?= g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wshadow -Wconversion -Wpedantic -Ithird_party
SRCS = $(wildcard src/*.cpp)

main: $(SRCS) $(wildcard src/*.hpp) $(wildcard third_party/*/*.hpp)
	$(CXX) $(CXXFLAGS) $(SRCS) -o main

run: main
	./main

clean:
	rm -f main main.exe
