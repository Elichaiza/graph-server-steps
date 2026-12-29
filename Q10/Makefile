all: q10_Vector_List

run: q10_Vector_List
	./q10_Vector_List


q10_Vector_List:q10_Vector_List.cpp
		g++ -std=c++11 -pg -g -o q10_Vector_List q10_Vector_List.cpp proactor.cpp -lpthread

clean:
	rm -f q q10_Vector_List *.o

.PHONY: clean run all q10_Vector_List