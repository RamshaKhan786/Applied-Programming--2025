// Stack.h
#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// History Action class
class HistoryAction {
public:
    string action;
    string details;
    string timestamp;
    
    HistoryAction() : action(""), details(""), timestamp("") {}
    
    HistoryAction(string a, string d) : action(a), details(d) {
        time_t now = time(0);
        timestamp = ctime(&now);
        if (!timestamp.empty() && timestamp[timestamp.length()-1] == '\n') {
            timestamp.pop_back();
        }
    }
    
    void display() const {
        cout << "\n[" << timestamp << "] " << action;
        cout << "\n  Details: " << details;
        cout << "\n  ----------------------------";
    }
    
    string serialize() const {
        return action + "|" + details + "|" + timestamp;
    }
    
    static HistoryAction deserialize(string data) {
        HistoryAction h;
        size_t pos = 0;
        string token;
        int field = 0;
        
        while ((pos = data.find('|')) != string::npos) {
            token = data.substr(0, pos);
            if (field == 0) h.action = token;
            else if (field == 1) h.details = token;
            data.erase(0, pos + 1);
            field++;
        }
        if (!data.empty()) {
            h.timestamp = data;
        }
        return h;
    }
};

// Node for Stack
template <typename T>
class StackNode {
public:
    T data;
    StackNode* next;
    
    StackNode(T val) : data(val), next(nullptr) {}
};

// Stack class (LIFO)
template <typename T>
class Stack {
private:
    StackNode<T>* top;
    int size;

public:
    Stack() : top(nullptr), size(0) {}
    
    // Push element
    void push(T data) {
        StackNode<T>* newNode = new StackNode<T>(data);
        newNode->next = top;
        top = newNode;
        size++;
    }
    
    // Pop element
    bool pop(T& data) {
        if (!top) {
            return false;
        }
        StackNode<T>* temp = top;
        data = top->data;
        top = top->next;
        delete temp;
        size--;
        return true;
    }
    
    // Peek top element
    bool peek(T& data) {
        if (!top) {
            return false;
        }
        data = top->data;
        return true;
    }
    
    // Check if empty
    bool isEmpty() const {
        return top == nullptr;
    }
    
    // Get size
    int getSize() const {
        return size;
    }
    
    // Display all elements
    void display() {
        StackNode<T>* temp = top;
        int count = 0;
        while (temp) {
            cout << "\n--- Entry " << ++count << " ---";
            temp->data.display();
            temp = temp->next;
        }
    }
    
    // Destructor
    ~Stack() {
        while (top) {
            StackNode<T>* temp = top;
            top = top->next;
            delete temp;
        }
    }
};

#endif