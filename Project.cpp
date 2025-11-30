// Project.cpp
#include "Project.h"

int Project::nextId = 1;

Project::Project() {
    projectId = nextId++;
    name = "";
    description = "";
    status = "Active";
}

Project::Project(string n, string d) {
    projectId = nextId++;
    name = n;
    description = d;
    status = "Active";
}

int Project::getId() const { return projectId; }
string Project::getName() const { return name; }
string Project::getDescription() const { return description; }
string Project::getStatus() const { return status; }
LinkedList<Task>& Project::getTasks() { return tasks; }

void Project::setName(string n) { name = n; }
void Project::setDescription(string d) { description = d; }
void Project::setStatus(string s) { status = s; }

void Project::addTask(Task t) {
    t.setProjectId(projectId);
    tasks.add(t);
}

void Project::display() const {
    cout << "\n========================================";
    cout << "\nProject ID: " << projectId;
    cout << "\nName: " << name;
    cout << "\nDescription: " << description;
    cout << "\nStatus: " << status;
    cout << "\nTasks Count: " << tasks.getSize();
    cout << "\n========================================";
}

string Project::serialize() const {
    return to_string(projectId) + "|" + name + "|" + description + "|" + status;
}

Project Project::deserialize(string data) {
    Project p;
    size_t pos = 0;
    string token;
    int field = 0;
    
    while ((pos = data.find('|')) != string::npos) {
        token = data.substr(0, pos);
        if (field == 0) p.projectId = stoi(token);
        else if (field == 1) p.name = token;
        else if (field == 2) p.description = token;
        data.erase(0, pos + 1);
        field++;
    }
    if (!data.empty()) {
        p.status = data;
    }
    return p;
}

ostream& operator<<(ostream& os, const Project& p) {
    os << "Project[" << p.projectId << "]: " << p.name << " (" << p.status << ")";
    return os;
}