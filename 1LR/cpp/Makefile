CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
SRC = main.cpp exec.cpp storage.cpp array.cpp flist.cpp llist.cpp stack.cpp queue.cpp tree.cpp
OBJ = $(SRC:.cpp=.o)
HDR = $(wildcard *.h)

dbms: $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o dbms

%.o: %.cpp $(HDR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) dbms

.PHONY: clean
