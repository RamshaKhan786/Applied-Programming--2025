// User.cpp
#include "User.h"

User::User() {
    username = "";
    password = "";
    role = "Developer";
}

User::User(string u, string p, string r) {
    username = u;
    password = p;
    role = r;
}

string User::getUsername() const { return username; }
string User::getPassword() const { return password; }
string User::getRole() const { return role; }

void User::setPassword(string p) { password = p; }
void User::setRole(string r) { role = r; }

bool User::authenticate(string u, string p) const {
    return username == u && password == p;
}

void User::display() const {
    cout << "\nUsername: " << username;
    cout << "\nRole: " << role;
    cout << "\n----------------------------";
}

string User::serialize() const {
    return username + "|" + password + "|" + role;
}

User User::deserialize(string data) {
    User u;
    size_t pos = 0;
    string token;
    int field = 0;
    
    while ((pos = data.find('|')) != string::npos) {
        token = data.substr(0, pos);
        if (field == 0) u.username = token;
        else if (field == 1) u.password = token;
        data.erase(0, pos + 1);
        field++;
    }
    if (!data.empty()) {
        u.role = data;
    }
    return u;
}