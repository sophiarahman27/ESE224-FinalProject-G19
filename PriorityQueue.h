// PriorityQueue.h
// ESE 224 Fall 2026 Final Project (Part II) - Bonus 2
// Team members: Sophia Rahman and Nafisa Patwary
//
// Binary max-heap class template backed by a dynamic array (new[] / delete[]).

#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

template <typename T>
class PriorityQueue {
private:
    T* data;       // dynamic array storing heap elements
    int capacity;  // current allocated size of data
    int count;     // number of elements currently in the heap
    
    void resize() { //double array capacity when array is full
        int newCap = capacity * 2;
        T* newData = new T[newCap]; //allocate new array
        for (int i = 0; i < count; ++i) {
            newData[i] = data[i];
        }
        delete[] data; //free old array
        data = newData; //free old array
        capacity = newCap;
    }

    void siftUp(int idx) { //restore max-heap property upward after inserting a new element
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (data[parent] < data[idx]) { //if parent is less than child, swap
                T temp = data[parent];
                data[parent] = data[idx]; //swap parent and child
                data[idx] = temp;
                idx = parent;
            } 
            else {
                break;
            }
        }
    }

    //restore max-heap property downward after removing the root element
    void siftDown(int idx) {
        while (true) {
            int left = 2 * idx + 1; //left
            int right = 2 * idx + 2; //right
            int largest = idx; //index of the largest value among current node and its children

            //find the largest value among current node and its children
            if (left < count && data[largest] < data[left]) {
                largest = left;
            }
            if (right < count && data[largest] < data[right]) {
                largest = right;
            }

            //swap current node with the largest child if necessary, otherwise break
            if (largest != idx) {
                T temp = data[idx];
                data[idx] = data[largest]; //swap current node with the largest child
                data[largest] = temp;
                idx = largest;
            } 
            else {
                break;
            }
        }
    }

public:
    //constructor initializes dynamic array with initial capacity and sets count to 0
    PriorityQueue(int initialCap = 16) : capacity(initialCap), count(0) {
        data = new T[capacity];
    }

    //destructor frees the dynamic array
    ~PriorityQueue() {
        delete[] data;
    }

    //rule of three
    PriorityQueue(const PriorityQueue&) = delete;
    PriorityQueue& operator=(const PriorityQueue&) = delete;

    //inserts a new item into the priority queue, resizing if necessary
    void push(const T& item) {
        if (count == capacity) {
            resize();  //if the array is full, double its capacity
        }
        data[count] = item;
        siftUp(count);
        ++count;
    }

    //removes the highest-priority item from the priority queue and stores it in item, returning true if successful, false if the queue is empty
    bool pop(T& item) {
        if (count == 0) {
            return false;
        }
        item = data[0];
        --count; //decrement count before sifting down
        if (count > 0) {
            data[0] = data[count];
            siftDown(0); //restore max-heap property after removing the root
        }
        return true;
    }

    //peeks at the highest-priority item without removing it, returning true if successful, false if the queue is empty
    bool top(T& item) const {
        if (count == 0) {
            return false; //return false if the queue is empty
        }
        item = data[0];
        return true;
    }

    //returns true if the priority queue is empty, false otherwise
    bool isEmpty() const { 
        return count == 0; 
    }
    int size() const { 
        return count; 
    }
    void clear() { 
        count = 0; 
    }
};

#endif