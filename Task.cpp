// Task.cpp
#include "Task.h"

int Task::nextId = 1;

Task::Task() {
    taskId = nextId++;
    title = "";
    description = "";
    status = "Pending";
    priority = 1;
    assignedTo = "Unassigned";
    projectId = -1;
}

Task::Task(string t, string d, int p, int pid) {
    taskId = nextId++;
    title = t;
    description = d;
    status = "Pending";
    priority = p;
    assignedTo = "Unassigned";
    projectId = pid;
}

int Task::getId() const { return taskId; }
string Task::getTitle() const { return title; }
string Task::getDescription() const { return description; }
string Task::getStatus() const { return status; }
int Task::getPriority() const { return priority; }
string Task::getAssignedTo() const { return assignedTo; }
int Task::getProjectId() const { return projectId; }

void Task::setTitle(string t) { title = t; }
void Task::setDescription(string d) { description = d; }
void Task::setStatus(string s) { status = s; }
void Task::setPriority(int p) { priority = p; }
void Task::setAssignedTo(string user) { assignedTo = user; }
void Task::setProjectId(int pid) { projectId = pid; }

void Task::display() const {
    cout << "\n  Task ID: " << taskId;
    cout << "\n  Title: " << title;
    cout << "\n  Description: " << description;
    cout << "\n  Status: " << status;
    cout << "\n  Priority: " << priority;
    cout << "\n  Assigned To: " << assignedTo;
    cout << "\n  ----------------------------";
}

string Task::serialize() const {
    return to_string(taskId) + "|" + title + "|" + description + "|" + 
           status + "|" + to_string(priority) + "|" + assignedTo + "|" + 
           to_string(projectId);
}

Task Task::deserialize(string data) {
    Task t;
    size_t pos = 0;
    string token;
    int field = 0;
    
    while ((pos = data.find('|')) != string::npos) {
        token = data.substr(0, pos);
        if (field == 0) t.taskId = stoi(token);
        else if (field == 1) t.title = token;
        else if (field == 2) t.description = token;
        else if (field == 3) t.status = token;
        else if (field == 4) t.priority = stoi(token);
        else if (field == 5) t.assignedTo = token;
        data.erase(0, pos + 1);
        field++;
    }
    if (!data.empty()) {
        t.projectId = stoi(data);
    }
    return t;
}

ostream& operator<<(ostream& os, const Task& t) {
    os << "Task[" << t.taskId << "]: " << t.title << " (" << t.status << ")";
    return os;
}