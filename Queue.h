// Queue.h
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

// Node for Queue
template <typename T>
class QueueNode {
public:
    T data;
    QueueNode* next;
    
    QueueNode(T val) : data(val), next(nullptr) {}
};

// Queue class (FIFO)
template <typename T>
class Queue {
private:
    QueueNode<T>* front;
    QueueNode<T>* rear;
    int size;

public:
    Queue() : front(nullptr), rear(nullptr), size(0) {}
    
    // Add element to rear
    void enqueue(T data) {
        QueueNode<T>* newNode = new QueueNode<T>(data);
        if (!rear) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        size++;
    }
    
    // Remove element from front
    bool dequeue(T& data) {
        if (!front) {
            return false;
        }
        QueueNode<T>* temp = front;
        data = front->data;
        front = front->next;
        if (!front) {
            rear = nullptr;
        }
        delete temp;
        size--;
        return true;
    }
    
    // Peek front element
    bool peek(T& data) {
        if (!front) {
            return false;
        }
        data = front->data;
        return true;
    }
    
    // Check if empty
    bool isEmpty() const {
        return front == nullptr;
    }
    
    // Get size
    int getSize() const {
        return size;
    }
    
    // Display all elements
    void display() {
        QueueNode<T>* temp = front;
        int count = 0;
        while (temp) {
            cout << "\n" << ++count << ". " << temp->data;
            temp = temp->next;
        }
    }
    
    // Operator overloading: merge two queues
    Queue operator+(const Queue& other) {
        Queue result;
        QueueNode<T>* temp = this->front;
        while (temp) {
            result.enqueue(temp->data);
            temp = temp->next;
        }
        temp = other.front;
        while (temp) {
            result.enqueue(temp->data);
            temp = temp->next;
        }
        return result;
    }
    
    // Destructor
    ~Queue() {
        while (front) {
            QueueNode<T>* temp = front;
            front = front->next;
            delete temp;
        }
    }
};

#endif