// Project.h
#ifndef PROJECT_H
#define PROJECT_H

#include <string>
#include <iostream>
#include "Task.h"
#include "LinkedList.h"
using namespace std;

class Project {
private:
    static int nextId;
    int projectId;
    string name;
    string description;
    string status;  // Active, Completed, On Hold
    LinkedList<Task> tasks;

public:
    // Constructors
    Project();
    Project(string n, string d);
    
    // Getters
    int getId() const;
    string getName() const;
    string getDescription() const;
    string getStatus() const;
    LinkedList<Task>& getTasks();
    
    // Setters
    void setName(string n);
    void setDescription(string d);
    void setStatus(string s);
    
    // Task management
    void addTask(Task t);
    
    // Display
    void display() const;
    
    // File operations
    string serialize() const;
    static Project deserialize(string data);
    
    // Operator overloading
    friend ostream& operator<<(ostream& os, const Project& p);
};

#endif