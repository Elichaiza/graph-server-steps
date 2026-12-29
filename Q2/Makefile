all: q2Deque q2List Vector_List Matrix

run: q2Deque
	./q2Deque

run2: q2List
	./q2List

run3:Matrix
	./Matrix

run4:Vector_List
	./Vector_List

q2Deque: q2Deque.cpp
	g++ -std=c++11 -pg -o q2Deque q2Deque.cpp

q2List: q2List.cpp
	g++ -std=c++11 -pg -o q2List q2List.cpp

Matrix: Matrix.cpp
	g++ -std=c++11 -pg -o Matrix Matrix.cpp

Vector_List:Vector_List.cpp
		g++ -std=c++11 -pg -o Vector_List Vector_List.cpp

clean:
	rm -f q2Deque q2List  Vector_List Matrix *.o

.PHONY: clean run run2 run3 run4 all