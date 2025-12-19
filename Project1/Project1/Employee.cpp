#include "Employee.h"
#include <iostream>
#include <cstring>

int Employee::nextEmployeeId = 1000;

Employee::Employee(const char* username, const char* password, const char* email,
                   double salary, const char* position)
    : User(username, password, email), employeeId(nextEmployeeId++), salary(salary) {
    this->position = new char[strlen(position) + 1];
    strcpy_s(this->position, strlen(position) + 1, position);
}

Employee::~Employee() {
    delete[] position;
}

Employee::Employee(const Employee& other) : User(other), employeeId(other.employeeId), 
                                             salary(other.salary) {
    position = new char[strlen(other.position) + 1];
    strcpy_s(position, strlen(other.position) + 1, other.position);
}

Employee& Employee::operator=(const Employee& other) {
    if (this != &other) {
        User::operator=(other);
        
        delete[] position;
        
        employeeId = other.employeeId;
        salary = other.salary;
        
        position = new char[strlen(other.position) + 1];
        strcpy_s(position, strlen(other.position) + 1, other.position);
    }
    return *this;
}

int Employee::getEmployeeId() const {
    return employeeId;
}

double Employee::getSalary() const {
    return salary;
}

const char* Employee::getPosition() const {
    return position;
}

void Employee::setSalary(double salary) {
    this->salary = salary;
}

void Employee::setPosition(const char* position) {
    delete[] this->position;
    this->position = new char[strlen(position) + 1];
    strcpy_s(this->position, strlen(position) + 1, position);
}

void Employee::displayInfo() const {
    User::displayInfo();
    std::cout << "Employee ID: " << employeeId << std::endl;
    std::cout << "Position: " << position << std::endl;
    std::cout << "Salary: " << salary << " TL" << std::endl;
}

