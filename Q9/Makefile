all: q9_Vector_List

run: q9_Vector_List
	./q9_Vector_List


q9_Vector_List:q9_Vector_List.cpp
		g++ -std=c++11 -pg -g -o q9_Vector_List q9_Vector_List.cpp proactor.cpp -lpthread

clean:
	rm -f q q9_Vector_List *.o

.PHONY: clean run all q9_Vector_List