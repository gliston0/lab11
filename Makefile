CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

all: lab11

lab11: main.o
	$(CXX) $(CXXFLAGS) -o lab11 main.o

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

clean:
	rm -f *.o lab11
