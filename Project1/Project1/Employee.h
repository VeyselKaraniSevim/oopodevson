#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "User.h"

class Employee : public User {
protected:
    int employeeId;
    double salary;
    char* position;
    static int nextEmployeeId;

public:
    Employee(const char* username, const char* password, const char* email,
             double salary, const char* position);
    virtual ~Employee();
    
    // Copy constructor
    Employee(const Employee& other);
    
    // Assignment operator
    Employee& operator=(const Employee& other);
    
    // Getter functions
    int getEmployeeId() const;
    double getSalary() const;
    const char* getPosition() const;
    
    // Setter functions
    void setSalary(double salary);
    void setPosition(const char* position);
    
    // Pure virtual function - makes Employee abstract
    virtual void performDuty() = 0;
    
    // Override virtual function
    void displayInfo() const override;
};

#endif // EMPLOYEE_H

