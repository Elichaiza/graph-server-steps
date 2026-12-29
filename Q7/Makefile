all: q7_Vector_List

run: q7_Vector_List
	./q7_Vector_List


q7_Vector_List:q7_Vector_List.cpp
		g++ -std=c++11 -pg -g -o q7_Vector_List q7_Vector_List.cpp -lpthread

clean:
	rm -f q q7_Vector_List *.o

.PHONY: clean run all q7_Vector_List