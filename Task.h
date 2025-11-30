// Task.h
#ifndef TASK_H
#define TASK_H

#include <string>
#include <iostream>
using namespace std;

class Task {
private:
    static int nextId;
    int taskId;
    string title;
    string description;
    string status;      // Pending, In Progress, Completed
    int priority;       // 1-5
    string assignedTo;
    int projectId;

public:
    // Constructors
    Task();
    Task(string t, string d, int p, int pid);
    
    // Getters
    int getId() const;
    string getTitle() const;
    string getDescription() const;
    string getStatus() const;
    int getPriority() const;
    string getAssignedTo() const;
    int getProjectId() const;
    
    // Setters
    void setTitle(string t);
    void setDescription(string d);
    void setStatus(string s);
    void setPriority(int p);
    void setAssignedTo(string user);
    void setProjectId(int pid);
    
    // Display
    void display() const;
    
    // File operations
    string serialize() const;
    static Task deserialize(string data);
    
    // Operator overloading
    friend ostream& operator<<(ostream& os, const Task& t);
};

#endif