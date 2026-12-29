all: Vector_List

run: Vector_List
	./Vector_List


Vector_List:Vector_List.cpp Vector_List.hpp
		g++ -std=c++11 -pg -o Vector_List Vector_List.cpp

clean:
	rm -f q Vector_List *.o

.PHONY: clean run all