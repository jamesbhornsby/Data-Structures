#include <iostream>
#include <string>
#include "PriorityQueue.h"

int main() {
	PriorityQueue<std::string> stringPQ;
	
	stringPQ.Enqueue("very low priority item", 3);
	stringPQ.Enqueue("low priority item", 2);
	stringPQ.Enqueue("low priority item", 2);
	stringPQ.Enqueue("high priority item", 1);
	while (!stringPQ.IsEmpty()) {
		std::cout << stringPQ.Dequeue() << "\n";
	}
	

	PriorityQueue<int> intPQ(8);
	
	intPQ.Enqueue(4,4);
	intPQ.Enqueue(5,5);
	intPQ.Enqueue(2,2);
	intPQ.Enqueue(3,3);
	intPQ.Enqueue(8,8);
	intPQ.Enqueue(6,6);
	intPQ.Enqueue(7,7);
	intPQ.Enqueue(1,1);

	while(!intPQ.IsEmpty()){
		std::cout << intPQ.Dequeue() << "\n";
	}
	
}