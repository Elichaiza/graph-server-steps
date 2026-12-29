all: q6_reactor_Vector_List

run: q6_reactor_Vector_List.cpp
	./q6_reactor_Vector_List.cpp


q6_reactor_Vector_List:q6_reactor_Vector_List.cpp
		g++ -std=c++11 -pg -g -o q6_reactor_Vector_List q6_reactor_Vector_List.cpp reactor.cpp reactor.hpp Vector_List.hpp

clean:
	rm -f q q6_reactor_Vector_List *.o

.PHONY: clean run all q6_reactor_Vector_List