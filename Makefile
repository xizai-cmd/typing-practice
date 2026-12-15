CXX ?= g++
CXXFLAGS = -std=c++17 -Wall -Wextra -fsanitize=address,undefined -Ithird_party
SRCS = $(wildcard src/*.cpp)

main: $(SRCS) $(wildcard src/*.hpp)
	$(CXX) $(CXXFLAGS) $(SRCS) -o main

run: main
	./main

clean:
	rm -f main
