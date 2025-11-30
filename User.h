// User.h
#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>
using namespace std;

class User {
private:
    string username;
    string password;
    string role;  // Project Manager, Team Lead, Developer

public:
    // Constructors
    User();
    User(string u, string p, string r);
    
    // Getters
    string getUsername() const;
    string getPassword() const;
    string getRole() const;
    
    // Setters
    void setPassword(string p);
    void setRole(string r);
    
    // Authentication
    bool authenticate(string u, string p) const;
    
    // Display
    void display() const;
    
    // File operations
    string serialize() const;
    static User deserialize(string data);
};

#endif