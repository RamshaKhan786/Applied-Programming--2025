// PMTTS.cpp (PART 1)
// IMPORTANT: This is part 1 of 2. Combine both parts into one PMTTS.cpp file
#include "PMTTS.h"
#include <fstream>
#include <limits>

PMTTS::PMTTS() : currentUser(nullptr) {
    users.add(User("admin", "admin123", "Project Manager"));
    users.add(User("dev1", "dev123", "Developer"));
    users.add(User("lead1", "lead123", "Team Lead"));
}

void PMTTS::addHistory(string action, string details) {
    history.push(HistoryAction(action, details));
}

Project* PMTTS::findProjectById(int id) {
    for (int i = 0; i < projects.getSize(); i++) {
        Project* p = projects.get(i);
        if (p && p->getId() == id) return p;
    }
    return nullptr;
}

Task* PMTTS::findTaskById(int projectId, int taskId) {
    Project* p = findProjectById(projectId);
    if (!p) return nullptr;
    for (int i = 0; i < p->getTasks().getSize(); i++) {
        Task* t = p->getTasks().get(i);
        if (t && t->getId() == taskId) return t;
    }
    return nullptr;
}

bool PMTTS::login() {
    string username, password;
    cout << "\n========== LOGIN ==========";
    cout << "\nUsername: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;
    
    for (int i = 0; i < users.getSize(); i++) {
        User* user = users.get(i);
        if (user && user->authenticate(username, password)) {
            currentUser = user;
            cout << "\n✓ Login successful! Welcome, " << username;
            cout << "\n  Role: " << user->getRole();
            addHistory("User Login", username + " logged in");
            return true;
        }
    }
    cout << "\n✗ Invalid credentials!";
    return false;
}

void PMTTS::logout() {
    if (currentUser) {
        addHistory("User Logout", currentUser->getUsername() + " logged out");
        currentUser = nullptr;
        cout << "\n✓ Logged out successfully!";
    }
}

bool PMTTS::hasPermission(string requiredRole) {
    if (!currentUser) return false;
    if (currentUser->getRole() == "Project Manager") return true;
    if (requiredRole == "Team Lead" && currentUser->getRole() == "Team Lead") return true;
    if (requiredRole == "Developer") return true;
    return false;
}

void PMTTS::manageUsers() {
    while (true) {
        cout << "\n\n========== USER MANAGEMENT ==========";
        cout << "\n1. Add User";
        cout << "\n2. View All Users";
        cout << "\n3. Back";
        cout << "\nChoice: ";
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 1) addUser();
        else if (choice == 2) viewUsers();
        else if (choice == 3) break;
        else cout << "\n✗ Invalid choice!";
    }
}

void PMTTS::addUser() {
    if (!hasPermission("Project Manager")) {
        cout << "\n✗ Access denied! Only Project Managers can add users.";
        return;
    }
    string username, password, role;
    cout << "\n--- Add New User ---";
    cout << "\nUsername: ";
    getline(cin, username);
    cout << "Password: ";
    getline(cin, password);
    cout << "Role (Project Manager/Team Lead/Developer): ";
    getline(cin, role);
    users.add(User(username, password, role));
    cout << "\n✓ User added successfully!";
    addHistory("User Added", username + " (" + role + ")");
}

void PMTTS::viewUsers() {
    cout << "\n\n========== ALL USERS ==========";
    if (users.getSize() == 0) {
        cout << "\nNo users found!";
        return;
    }
    for (int i = 0; i < users.getSize(); i++) {
        User* u = users.get(i);
        if (u) {
            cout << "\n" << (i+1) << ".";
            u->display();
        }
    }
}

void PMTTS::manageProjects() {
    while (true) {
        cout << "\n\n========== PROJECT MANAGEMENT ==========";
        cout << "\n1. Add Project";
        cout << "\n2. View All Projects";
        cout << "\n3. Update Project";
        cout << "\n4. Delete Project";
        cout << "\n5. Back";
        cout << "\nChoice: ";
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 1) addProject();
        else if (choice == 2) viewProjects();
        else if (choice == 3) updateProject();
        else if (choice == 4) deleteProject();
        else if (choice == 5) break;
        else cout << "\n✗ Invalid choice!";
    }
}

void PMTTS::addProject() {
    if (!hasPermission("Project Manager")) {
        cout << "\n✗ Access denied! Only Project Managers can add projects.";
        return;
    }
    string name, desc;
    cout << "\n--- Add New Project ---";
    cout << "\nProject Name: ";
    getline(cin, name);
    cout << "Description: ";
    getline(cin, desc);
    Project p(name, desc);
    projects.add(p);
    cout << "\n✓ Project added successfully! (ID: " << p.getId() << ")";
    addHistory("Project Created", name);
}

void PMTTS::viewProjects() {
    cout << "\n\n========== ALL PROJECTS ==========";
    if (projects.getSize() == 0) {
        cout << "\nNo projects found!";
        return;
    }
    for (int i = 0; i < projects.getSize(); i++) {
        Project* p = projects.get(i);
        if (p) p->display();
    }
}

void PMTTS::updateProject() {
    if (!hasPermission("Project Manager")) {
        cout << "\n✗ Access denied!";
        return;
    }
    int id;
    cout << "\nEnter Project ID to update: ";
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Project* p = findProjectById(id);
    if (!p) {
        cout << "\n✗ Project not found!";
        return;
    }
    string name, desc, status;
    cout << "\nNew Name (current: " << p->getName() << "): ";
    getline(cin, name);
    cout << "New Description: ";
    getline(cin, desc);
    cout << "New Status (Active/Completed/On Hold): ";
    getline(cin, status);
    if (!name.empty()) p->setName(name);
    if (!desc.empty()) p->setDescription(desc);
    if (!status.empty()) p->setStatus(status);
    cout << "\n✓ Project updated successfully!";
    addHistory("Project Updated", p->getName());
}

void PMTTS::deleteProject() {
    if (!hasPermission("Project Manager")) {
        cout << "\n✗ Access denied!";
        return;
    }
    int id;
    cout << "\nEnter Project ID to delete: ";
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (int i = 0; i < projects.getSize(); i++) {
        Project* p = projects.get(i);
        if (p && p->getId() == id) {
            string name = p->getName();
            projects.remove(i);
            cout << "\n✓ Project deleted successfully!";
            addHistory("Project Deleted", name);
            return;
        }
    }
    cout << "\n✗ Project not found!";
}

void PMTTS::manageTasks() {
    while (true) {
        cout << "\n\n========== TASK MANAGEMENT ==========";
        cout << "\n1. Add Task to Project";
        cout << "\n2. View All Tasks";
        cout << "\n3. Update Task";
        cout << "\n4. Delete Task";
        cout << "\n5. Back";
        cout << "\nChoice: ";
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 1) addTaskToProject();
        else if (choice == 2) viewAllTasks();
        else if (choice == 3) updateTask();
        else if (choice == 4) deleteTask();
        else if (choice == 5) break;
        else cout << "\n✗ Invalid choice!";
    }
}

void PMTTS::addTaskToProject() {
    int projectId;
    cout << "\nEnter Project ID: ";
    cin >> projectId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Project* p = findProjectById(projectId);
    if (!p) {
        cout << "\n✗ Project not found!";
        return;
    }
    string title, desc;
    int priority;
    cout << "\n--- Add New Task ---";
    cout << "\nTask Title: ";
    getline(cin, title);
    cout << "Description: ";
    getline(cin, desc);
    cout << "Priority (1-5): ";
    cin >> priority;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Task t(title, desc, priority, projectId);
    p->addTask(t);
    pendingAssignments.enqueue(t);
    cout << "\n✓ Task added successfully! (ID: " << t.getId() << ")";
    cout << "\n  Task added to pending assignments queue.";
    addHistory("Task Created", title + " in project " + p->getName());
}

// CONTINUE TO PART 2...
// PMTTS.cpp (PART 2)
// IMPORTANT: Append this to the end of PART 1 to create complete PMTTS.cpp

void PMTTS::viewAllTasks() {
    cout << "\n\n========== ALL TASKS ==========";
    bool foundTasks = false;
    for (int i = 0; i < projects.getSize(); i++) {
        Project* p = projects.get(i);
        if (p && p->getTasks().getSize() > 0) {
            cout << "\n\nProject: " << p->getName();
            cout << "\n" << string(40, '-');
            for (int j = 0; j < p->getTasks().getSize(); j++) {
                Task* t = p->getTasks().get(j);
                if (t) {
                    t->display();
                    foundTasks = true;
                }
            }
        }
    }
    if (!foundTasks) cout << "\nNo tasks found!";
}

void PMTTS::updateTask() {
    int projectId, taskId;
    cout << "\nEnter Project ID: ";
    cin >> projectId;
    cout << "Enter Task ID: ";
    cin >> taskId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Task* t = findTaskById(projectId, taskId);
    if (!t) {
        cout << "\n✗ Task not found!";
        return;
    }
    cout << "\n--- Update Task ---";
    cout << "\n1. Update Title";
    cout << "\n2. Update Description";
    cout << "\n3. Update Priority";
    cout << "\n4. Update Status";
    cout << "\nChoice: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (choice == 1) {
        string title;
        cout << "New Title: ";
        getline(cin, title);
        t->setTitle(title);
    } else if (choice == 2) {
        string desc;
        cout << "New Description: ";
        getline(cin, desc);
        t->setDescription(desc);
    } else if (choice == 3) {
        int priority;
        cout << "New Priority (1-5): ";
        cin >> priority;
        t->setPriority(priority);
    } else if (choice == 4) {
        string status;
        cout << "New Status (Pending/In Progress/Completed): ";
        getline(cin, status);
        t->setStatus(status);
    }
    cout << "\n✓ Task updated successfully!";
    addHistory("Task Updated", t->getTitle());
}

void PMTTS::deleteTask() {
    int projectId, taskId;
    cout << "\nEnter Project ID: ";
    cin >> projectId;
    cout << "Enter Task ID: ";
    cin >> taskId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Project* p = findProjectById(projectId);
    if (!p) {
        cout << "\n✗ Project not found!";
        return;
    }
    for (int i = 0; i < p->getTasks().getSize(); i++) {
        Task* t = p->getTasks().get(i);
        if (t && t->getId() == taskId) {
            string title = t->getTitle();
            p->getTasks().remove(i);
            cout << "\n✓ Task deleted successfully!";
            addHistory("Task Deleted", title);
            return;
        }
    }
    cout << "\n✗ Task not found!";
}

void PMTTS::assignTasks() {
    while (true) {
        cout << "\n\n========== TASK ASSIGNMENT ==========";
        cout << "\n1. Assign Task from Queue";
        cout << "\n2. View Pending Assignments";
        cout << "\n3. Back";
        cout << "\nChoice: ";
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 1) assignTaskFromQueue();
        else if (choice == 2) viewPendingAssignments();
        else if (choice == 3) break;
        else cout << "\n✗ Invalid choice!";
    }
}

void PMTTS::assignTaskFromQueue() {
    if (!hasPermission("Team Lead")) {
        cout << "\n✗ Access denied! Only Project Managers and Team Leads can assign tasks.";
        return;
    }
    if (pendingAssignments.isEmpty()) {
        cout << "\n✗ No pending assignments in queue!";
        return;
    }
    Task t;
    pendingAssignments.peek(t);
    cout << "\n--- Next Task in Queue ---";
    t.display();
    string username;
    cout << "\n\nAssign to (username): ";
    getline(cin, username);
    Task* actualTask = findTaskById(t.getProjectId(), t.getId());
    if (actualTask) {
        actualTask->setAssignedTo(username);
        actualTask->setStatus("In Progress");
        pendingAssignments.dequeue(t);
        cout << "\n✓ Task assigned successfully to " << username << "!";
        addHistory("Task Assigned", t.getTitle() + " to " + username);
    } else {
        cout << "\n✗ Error: Task not found in project!";
    }
}

void PMTTS::viewPendingAssignments() {
    cout << "\n\n========== PENDING ASSIGNMENTS QUEUE ==========";
    if (pendingAssignments.isEmpty()) {
        cout << "\nNo pending assignments!";
        return;
    }
    cout << "\nTotal Pending: " << pendingAssignments.getSize();
    pendingAssignments.display();
}

void PMTTS::completeTasks() {
    while (true) {
        cout << "\n\n========== TASK COMPLETION ==========";
        cout << "\n1. Mark Task as Complete";
        cout << "\n2. View Completed Tasks";
        cout << "\n3. Back";
        cout << "\nChoice: ";
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 1) markTaskComplete();
        else if (choice == 2) viewCompletedTasks();
        else if (choice == 3) break;
        else cout << "\n✗ Invalid choice!";
    }
}

void PMTTS::markTaskComplete() {
    int projectId, taskId;
    cout << "\nEnter Project ID: ";
    cin >> projectId;
    cout << "Enter Task ID: ";
    cin >> taskId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Task* t = findTaskById(projectId, taskId);
    if (!t) {
        cout << "\n✗ Task not found!";
        return;
    }
    t->setStatus("Completed");
    cout << "\n✓ Task marked as completed!";
    addHistory("Task Completed", t->getTitle() + " by " + t->getAssignedTo());
}

void PMTTS::viewCompletedTasks() {
    cout << "\n\n========== COMPLETED TASKS ==========";
    bool foundCompleted = false;
    for (int i = 0; i < projects.getSize(); i++) {
        Project* p = projects.get(i);
        if (p) {
            for (int j = 0; j < p->getTasks().getSize(); j++) {
                Task* t = p->getTasks().get(j);
                if (t && t->getStatus() == "Completed") {
                    if (!foundCompleted) {
                        cout << "\n\nProject: " << p->getName();
                        cout << "\n" << string(40, '-');
                    }
                    t->display();
                    foundCompleted = true;
                }
            }
        }
    }
    if (!foundCompleted) cout << "\nNo completed tasks found!";
}

void PMTTS::viewHistory() {
    cout << "\n\n========== ACTION HISTORY ==========";
    if (history.isEmpty()) {
        cout << "\nNo history available!";
        return;
    }
    cout << "\nTotal Actions: " << history.getSize();
    history.display();
}

void PMTTS::saveData() {
    ofstream projFile("projects.txt");
    if (projFile.is_open()) {
        for (int i = 0; i < projects.getSize(); i++) {
            Project* p = projects.get(i);
            if (p) projFile << p->serialize() << "\n";
        }
        projFile.close();
    }
    ofstream taskFile("tasks.txt");
    if (taskFile.is_open()) {
        for (int i = 0; i < projects.getSize(); i++) {
            Project* p = projects.get(i);
            if (p) {
                for (int j = 0; j < p->getTasks().getSize(); j++) {
                    Task* t = p->getTasks().get(j);
                    if (t) taskFile << t->serialize() << "\n";
                }
            }
        }
        taskFile.close();
    }
    ofstream userFile("users.txt");
    if (userFile.is_open()) {
        for (int i = 0; i < users.getSize(); i++) {
            User* u = users.get(i);
            if (u) userFile << u->serialize() << "\n";
        }
        userFile.close();
    }
    cout << "\n✓ Data saved successfully!";
}

void PMTTS::loadData() {
    ifstream projFile("projects.txt");
    if (projFile.is_open()) {
        string line;
        while (getline(projFile, line)) {
            if (!line.empty()) projects.add(Project::deserialize(line));
        }
        projFile.close();
    }
    ifstream taskFile("tasks.txt");
    if (taskFile.is_open()) {
        string line;
        while (getline(taskFile, line)) {
            if (!line.empty()) {
                Task t = Task::deserialize(line);
                Project* p = findProjectById(t.getProjectId());
                if (p) p->addTask(t);
            }
        }
        taskFile.close();
    }
    ifstream userFile("users.txt");
    if (userFile.is_open()) {
        users = LinkedList<User>();
        string line;
        while (getline(userFile, line)) {
            if (!line.empty()) users.add(User::deserialize(line));
        }
        userFile.close();
    }
}

void PMTTS::run() {
    loadData();
    cout << "\n========================================\n";
    cout << "  PROJECT MANAGEMENT & TASK TRACKING   \n";
    cout << "========================================\n";
    while (true) {
        if (!currentUser) {
            cout << "\n\n1. Login\n2. Exit\nChoice: ";
            int choice;
            cin >> choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (choice == 1) login();
            else if (choice == 2) {
                saveData();
                cout << "\n\nGoodbye!\n";
                break;
            }
        } else {
            cout << "\n\n========== MAIN MENU ==========";
            cout << "\nLogged in as: " << currentUser->getUsername();
            cout << " (" << currentUser->getRole() << ")";
            cout << "\n\n1. User Management\n2. Project Management\n3. Task Management";
            cout << "\n4. Task Assignment\n5. Task Completion\n6. View History";
            cout << "\n7. Save Data\n8. Logout\nChoice: ";
            int choice;
            cin >> choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (choice == 1) manageUsers();
            else if (choice == 2) manageProjects();
            else if (choice == 3) manageTasks();
            else if (choice == 4) assignTasks();
            else if (choice == 5) completeTasks();
            else if (choice == 6) viewHistory();
            else if (choice == 7) saveData();
            else if (choice == 8) logout();
            else cout << "\n✗ Invalid choice!";
        }
    }
}