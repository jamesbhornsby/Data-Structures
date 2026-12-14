#pragma once
#include <iostream>
class InvalidPriorityQueueOperation {};
template <typename T>
struct Node {
	T value;
	int priority;
	Node() : value(), priority(0) {}
	Node(T v, int p) : value(v), priority(p) {}
	bool operator==(const Node& other) const {
		return this->priority == other.priority;
	}
	bool operator<(const Node& other) const {
		return this->priority < other.priority;
	}
	bool operator>(const Node& other) const {
		return this->priority > other.priority;
	}
	Node& operator=(const Node& other) {
		if (this != &other) {
			this->priority = other.priority;
			this->value = other.value;
		}
		return *this;
	}
};

// need to integrate my heap code into this.
template <typename T>
class PriorityQueue {
public:
	PriorityQueue();
	PriorityQueue(int startingCapacity);
	~PriorityQueue();
	void Enqueue(T val, int priority);
	
	T Dequeue();
	int Peak();
	bool IsEmpty();
	
private:
	void HeapDown(int root, int bottom);
	void HeapUp(int root, int bottom);
	
	int numElements, capacity;
	Node<T>* elements;

};
template <typename T>
PriorityQueue<T>::PriorityQueue() {
	numElements = 0;
	capacity = 4;
	elements = new Node<T>[capacity];
}
template <typename T>
PriorityQueue<T>::PriorityQueue(int initialCapacity) : capacity(initialCapacity) {
	numElements = 0;
	elements = new Node<T>[capacity];
}
template <typename T>
PriorityQueue<T>::~PriorityQueue() {
	delete[] elements;
}

template <typename T>
void PriorityQueue<T>::Enqueue(T val, int p) {
	Node<T> element(val, p);
	if (numElements == capacity) {
		capacity *= 2;
		Node<T>* temp = new Node<T>[capacity];
		for (int i = 0; i < numElements; i++) {
			temp[i] = elements[i];
		}
		delete[] elements;
		elements = temp;
	}
	int root = 0;
	int bottom = numElements;
	elements[bottom] = element;
	numElements++;
	HeapUp(root, bottom);
}

template <typename T>
T PriorityQueue<T>::Dequeue() {
	if (IsEmpty()) {
		throw InvalidPriorityQueueOperation();
	}
	int root = 0;
	Node<T> min = elements[root];
	elements[root] = elements[--numElements]; // combines the decreasing of numElements and the setting of root value to the bottom value ( numElements - 1).
	HeapDown(root, numElements - 1); // HeapDown handles case where numElements = 0 or -1.
	return min.value;
}

// private
template <typename T>
void PriorityQueue<T>::HeapUp(int root, int bottom) {
	int parentIndex;
	if (bottom > root) {
		parentIndex = (bottom - 1) / 2;

		if (elements[parentIndex] > elements[bottom]) {
			Node<T> temp = elements[parentIndex];
			elements[parentIndex] = elements[bottom];
			elements[bottom] = temp;
			HeapUp(root, parentIndex);
		}
	}
}

template <typename T>
void PriorityQueue<T>::HeapDown(int root, int bottom) {
	int minChildIndex, rightChildIndex, leftChildIndex;
	leftChildIndex = (root * 2) + 1;
	rightChildIndex = (root * 2) + 2;

	// Verify root is not leaf
	if (leftChildIndex <= bottom) {
		if (leftChildIndex == bottom) {
			minChildIndex = leftChildIndex;
		}
		else {
			if (elements[rightChildIndex] < elements[leftChildIndex]) {
				minChildIndex = rightChildIndex;
			}
			else {
				minChildIndex = leftChildIndex;
			}
		}
		if (elements[minChildIndex] < elements[root]) {
			Node<T> temp = elements[root];
			elements[root] = elements[minChildIndex];
			elements[minChildIndex] = temp;
			HeapDown(minChildIndex, bottom);
		}
	}
}

template <typename T>
int PriorityQueue<T>::Peak() {
	if (IsEmpty()) {
		throw InvalidPriorityQueueOperation();
	}
	int rootIndex = 0;
	return elements[rootIndex].value;

}

template <typename T>
bool PriorityQueue<T>::IsEmpty() { return numElements == 0; }
