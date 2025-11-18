CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11

OBJS = WordCount.o tddFuncs.o

all: lab06Test

lab06Test: lab06Test.o $(OBJS)
	$(CXX) $(CXXFLAGS) -o lab06Test lab06Test.o $(OBJS)

lab06Test.o: lab06Test.cpp WordCount.h tddFuncs.h
	$(CXX) $(CXXFLAGS) -c lab06Test.cpp

WordCount.o: WordCount.cpp WordCount.h
	$(CXX) $(CXXFLAGS) -c WordCount.cpp

tddFuncs.o: tddFuncs.cpp tddFuncs.h
	$(CXX) $(CXXFLAGS) -c tddFuncs.cpp

test: lab06Test
	./lab06Test

clean:
	rm -f *.o lab06Test

.PHONY: all test clean

