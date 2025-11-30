// PMTTS.h
#ifndef PMTTS_H
#define PMTTS_H

#include "Project.h"
#include "Task.h"
#include "User.h"
#include "LinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include <string>
using namespace std;

class PMTTS {
private:
    LinkedList<Project> projects;
    LinkedList<User> users;
    Queue<Task> pendingAssignments;
    Stack<HistoryAction> history;
    User* currentUser;
    
    // Helper functions
    void addHistory(string action, string details);
    Project* findProjectById(int id);
    Task* findTaskById(int projectId, int taskId);

public:
    PMTTS();
    
    // Authentication
    bool login();
    void logout();
    bool hasPermission(string requiredRole);
    
    // User Management
    void manageUsers();
    void addUser();
    void viewUsers();
    
    // Project Management
    void manageProjects();
    void addProject();
    void viewProjects();
    void updateProject();
    void deleteProject();
    
    // Task Management
    void manageTasks();
    void addTaskToProject();
    void viewAllTasks();
    void updateTask();
    void deleteTask();
    
    // Task Assignment
    void assignTasks();
    void assignTaskFromQueue();
    void viewPendingAssignments();
    
    // Task Completion
    void completeTasks();
    void markTaskComplete();
    void viewCompletedTasks();
    
    // History
    void viewHistory();
    
    // File Operations
    void saveData();
    void loadData();
    
    // Main Menu
    void run();
};

#endif