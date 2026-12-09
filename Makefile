CXX ?= g++
CXXFLAGS = -std=c++17 -Wall -Wextra -fsanitize=address,undefined -Ithird_party
HEADERS = $(wildcard src/*.hpp)
HEADERS_CPP = $(patsubst src/%.hpp, src/%.cpp, $(HEADERS))

main: src/main.cpp $(HEADERS_CPP) $(wildcard src/*.hpp)
	$(CXX) $(CXXFLAGS) $(HEADERS_CPP) src/main.cpp -o main

demo: src/demo.cpp $(HEADERS_CPP) $(wildcard src/*.hpp)
	$(CXX) $(CXXFLAGS) $(HEADERS_CPP) src/demo.cpp -o demo

run: main
	./main

clean:
	rm -f main demo
