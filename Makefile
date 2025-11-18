# Makefile for CS32 Lab06

CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11

# Object files
OBJS = WordCount.o tddFuncs.o

# Default target
all: lab06Test

# Build the test executable
lab06Test: lab06Test.o $(OBJS)
	$(CXX) $(CXXFLAGS) -o lab06Test lab06Test.o $(OBJS)

# Compile source files to object files
lab06Test.o: lab06Test.cpp WordCount.h tddFuncs.h
	$(CXX) $(CXXFLAGS) -c lab06Test.cpp

WordCount.o: WordCount.cpp WordCount.h
	$(CXX) $(CXXFLAGS) -c WordCount.cpp

tddFuncs.o: tddFuncs.cpp tddFuncs.h
	$(CXX) $(CXXFLAGS) -c tddFuncs.cpp

# Run tests
test: lab06Test
	./lab06Test

# Clean up generated files
clean:
	rm -f *.o lab06Test

.PHONY: all test clean

