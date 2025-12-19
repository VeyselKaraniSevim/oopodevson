#ifndef MANAGER_H
#define MANAGER_H

#include "Employee.h"
#include "MenuItem.h"
#include "FoodItem.h"
#include "DrinkItem.h"
#include "DeliveryPerson.h"

class Manager : public Employee {
private:
    int restaurantId;
    MenuItem** menuItems;
    int menuItemCount;
    int menuItemCapacity;
    Employee** employees;
    int employeeCount;
    int employeeCapacity;

public:
    Manager(const char* username, const char* password, const char* email,
            double salary, int restaurantId);
    ~Manager();
    
    // Copy constructor
    Manager(const Manager& other);
    
    // Assignment operator
    Manager& operator=(const Manager& other);
    
    // Getter functions
    int getRestaurantId() const;
    int getMenuItemCount() const;
    int getEmployeeCount() const;
    MenuItem* getMenuItem(int index) const;
    Employee* getEmployee(int index) const;
    
    // Menu management
    void addMenuItem(MenuItem* item);
    void removeMenuItem(int itemId);
    void displayMenu() const;
    void updateMenuItemPrice(int itemId, double newPrice);
    
    // Employee management
    void addEmployee(Employee* employee);
    void removeEmployee(int employeeId);
    void displayEmployees() const;
    
    // Override pure virtual function
    void performDuty() override;
    
    // Override virtual function
    void displayInfo() const override;
};

#endif // MANAGER_H

