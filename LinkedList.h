// LinkedList.h
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
using namespace std;

// Node class for Linked List
template <typename T>
class Node {
public:
    T data;
    Node* next;
    
    Node(T val) : data(val), next(nullptr) {}
};

// Linked List class
template <typename T>
class LinkedList {
private:
    Node<T>* head;
    int size;

public:
    LinkedList() : head(nullptr), size(0) {}
    
    // Add element to end
    void add(T data) {
        Node<T>* newNode = new Node<T>(data);
        if (!head) {
            head = newNode;
        } else {
            Node<T>* temp = head;
            while (temp->next) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        size++;
    }
    
    // Remove element at index
    bool remove(int index) {
        if (index < 0 || index >= size || !head) {
            return false;
        }
        
        if (index == 0) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
            size--;
            return true;
        }
        
        Node<T>* curr = head;
        for (int i = 0; i < index - 1; i++) {
            curr = curr->next;
        }
        Node<T>* temp = curr->next;
        curr->next = temp->next;
        delete temp;
        size--;
        return true;
    }
    
    // Get element at index
    T* get(int index) {
        if (index < 0 || index >= size) {
            return nullptr;
        }
        Node<T>* temp = head;
        for (int i = 0; i < index; i++) {
            temp = temp->next;
        }
        return &(temp->data);
    }
    
    // Get size
    int getSize() const {
        return size;
    }
    
    // Get head node
    Node<T>* getHead() const {
        return head;
    }
    
    // Display all elements
    void display() {
        Node<T>* temp = head;
        int count = 0;
        while (temp) {
            cout << "\n" << ++count << ". " << temp->data;
            temp = temp->next;
        }
    }
    
    // Destructor
    ~LinkedList() {
        while (head) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

#endif