#include "User.h"
#include <iostream>
#include <cstring>

int User::nextUserId = 1;

User::User(const char* username, const char* password, const char* email) 
    : userId(nextUserId++) {
    this->username = new char[strlen(username) + 1];
    strcpy_s(this->username, strlen(username) + 1, username);
    
    this->password = new char[strlen(password) + 1];
    strcpy_s(this->password, strlen(password) + 1, password);
    
    this->email = new char[strlen(email) + 1];
    strcpy_s(this->email, strlen(email) + 1, email);
}

User::~User() {
    delete[] username;
    delete[] password;
    delete[] email;
}

User::User(const User& other) : userId(other.userId) {
    username = new char[strlen(other.username) + 1];
    strcpy_s(username, strlen(other.username) + 1, other.username);
    
    password = new char[strlen(other.password) + 1];
    strcpy_s(password, strlen(other.password) + 1, other.password);
    
    email = new char[strlen(other.email) + 1];
    strcpy_s(email, strlen(other.email) + 1, other.email);
}

User& User::operator=(const User& other) {
    if (this != &other) {
        delete[] username;
        delete[] password;
        delete[] email;
        
        userId = other.userId;
        
        username = new char[strlen(other.username) + 1];
        strcpy_s(username, strlen(other.username) + 1, other.username);
        
        password = new char[strlen(other.password) + 1];
        strcpy_s(password, strlen(other.password) + 1, other.password);
        
        email = new char[strlen(other.email) + 1];
        strcpy_s(email, strlen(other.email) + 1, other.email);
    }
    return *this;
}

const char* User::getUsername() const {
    return username;
}

const char* User::getEmail() const {
    return email;
}

int User::getUserId() const {
    return userId;
}

void User::setUsername(const char* username) {
    delete[] this->username;
    this->username = new char[strlen(username) + 1];
    strcpy_s(this->username, strlen(username) + 1, username);
}

void User::setEmail(const char* email) {
    delete[] this->email;
    this->email = new char[strlen(email) + 1];
    strcpy_s(this->email, strlen(email) + 1, email);
}

bool User::verifyPassword(const char* password) const {
    return strcmp(this->password, password) == 0;
}

void User::displayInfo() const {
    std::cout << "User ID: " << userId << std::endl;
    std::cout << "Username: " << username << std::endl;
    std::cout << "Email: " << email << std::endl;
}

