#include "Manager.h"
#include <iostream>

Manager::Manager(const char* username, const char* password, const char* email,
                 double salary, int restaurantId)
    : Employee(username, password, email, salary, "Manager"),
      restaurantId(restaurantId), menuItemCount(0), menuItemCapacity(10),
      employeeCount(0), employeeCapacity(5) {
    menuItems = new MenuItem*[menuItemCapacity];
    employees = new Employee*[employeeCapacity];
    
    for (int i = 0; i < menuItemCapacity; i++) {
        menuItems[i] = nullptr;
    }
    for (int i = 0; i < employeeCapacity; i++) {
        employees[i] = nullptr;
    }
}

Manager::~Manager() {
    // Delete menu items
    for (int i = 0; i < menuItemCount; i++) {
        delete menuItems[i];
    }
    delete[] menuItems;
    
    // Note: We don't delete Employee pointers as they may be shared
    delete[] employees;
}

Manager::Manager(const Manager& other) : Employee(other), restaurantId(other.restaurantId),
                                         menuItemCount(other.menuItemCount),
                                         menuItemCapacity(other.menuItemCapacity),
                                         employeeCount(other.employeeCount),
                                         employeeCapacity(other.employeeCapacity) {
    menuItems = new MenuItem*[menuItemCapacity];
    for (int i = 0; i < menuItemCount; i++) {
        // Deep copy menu items
        if (dynamic_cast<FoodItem*>(other.menuItems[i])) {
            menuItems[i] = new FoodItem(*dynamic_cast<FoodItem*>(other.menuItems[i]));
        } else if (dynamic_cast<DrinkItem*>(other.menuItems[i])) {
            menuItems[i] = new DrinkItem(*dynamic_cast<DrinkItem*>(other.menuItems[i]));
        } else {
            menuItems[i] = nullptr;
        }
    }
    for (int i = menuItemCount; i < menuItemCapacity; i++) {
        menuItems[i] = nullptr;
    }
    
    employees = new Employee*[employeeCapacity];
    for (int i = 0; i < employeeCount; i++) {
        employees[i] = other.employees[i]; // Shallow copy
    }
    for (int i = employeeCount; i < employeeCapacity; i++) {
        employees[i] = nullptr;
    }
}

Manager& Manager::operator=(const Manager& other) {
    if (this != &other) {
        Employee::operator=(other);
        
        // Delete existing menu items
        for (int i = 0; i < menuItemCount; i++) {
            delete menuItems[i];
        }
        delete[] menuItems;
        delete[] employees;
        
        restaurantId = other.restaurantId;
        menuItemCount = other.menuItemCount;
        menuItemCapacity = other.menuItemCapacity;
        employeeCount = other.employeeCount;
        employeeCapacity = other.employeeCapacity;
        
        menuItems = new MenuItem*[menuItemCapacity];
        for (int i = 0; i < menuItemCount; i++) {
            if (dynamic_cast<FoodItem*>(other.menuItems[i])) {
                menuItems[i] = new FoodItem(*dynamic_cast<FoodItem*>(other.menuItems[i]));
            } else if (dynamic_cast<DrinkItem*>(other.menuItems[i])) {
                menuItems[i] = new DrinkItem(*dynamic_cast<DrinkItem*>(other.menuItems[i]));
            } else {
                menuItems[i] = nullptr;
            }
        }
        for (int i = menuItemCount; i < menuItemCapacity; i++) {
            menuItems[i] = nullptr;
        }
        
        employees = new Employee*[employeeCapacity];
        for (int i = 0; i < employeeCount; i++) {
            employees[i] = other.employees[i];
        }
        for (int i = employeeCount; i < employeeCapacity; i++) {
            employees[i] = nullptr;
        }
    }
    return *this;
}

int Manager::getRestaurantId() const {
    return restaurantId;
}

int Manager::getMenuItemCount() const {
    return menuItemCount;
}

int Manager::getEmployeeCount() const {
    return employeeCount;
}

MenuItem* Manager::getMenuItem(int index) const {
    if (index >= 0 && index < menuItemCount) {
        return menuItems[index];
    }
    return nullptr;
}

Employee* Manager::getEmployee(int index) const {
    if (index >= 0 && index < employeeCount) {
        return employees[index];
    }
    return nullptr;
}

void Manager::addMenuItem(MenuItem* item) {
    if (item == nullptr) {
        return;
    }
    
    if (menuItemCount >= menuItemCapacity) {
        int newCapacity = menuItemCapacity * 2;
        MenuItem** newItems = new MenuItem*[newCapacity];
        
        for (int i = 0; i < menuItemCount; i++) {
            newItems[i] = menuItems[i];
        }
        for (int i = menuItemCount; i < newCapacity; i++) {
            newItems[i] = nullptr;
        }
        
        delete[] menuItems;
        menuItems = newItems;
        menuItemCapacity = newCapacity;
    }
    
    menuItems[menuItemCount++] = item;
}

void Manager::removeMenuItem(int itemId) {
    for (int i = 0; i < menuItemCount; i++) {
        if (menuItems[i] && menuItems[i]->getItemId() == itemId) {
            delete menuItems[i];
            for (int j = i; j < menuItemCount - 1; j++) {
                menuItems[j] = menuItems[j + 1];
            }
            menuItems[--menuItemCount] = nullptr;
            break;
        }
    }
}

void Manager::displayMenu() const {
    std::cout << "\n=== Restaurant Menu ===" << std::endl;
    if (menuItemCount == 0) {
        std::cout << "Menu is empty." << std::endl;
        return;
    }
    
    for (int i = 0; i < menuItemCount; i++) {
        if (menuItems[i]) {
            std::cout << "\n[" << (i + 1) << "] ";
            menuItems[i]->showItem();
        }
    }
}

void Manager::updateMenuItemPrice(int itemId, double newPrice) {
    for (int i = 0; i < menuItemCount; i++) {
        if (menuItems[i] && menuItems[i]->getItemId() == itemId) {
            menuItems[i]->setPrice(newPrice);
            std::cout << "Price updated for item ID " << itemId << std::endl;
            return;
        }
    }
    std::cout << "Item not found!" << std::endl;
}

void Manager::addEmployee(Employee* employee) {
    if (employee == nullptr) {
        return;
    }
    
    if (employeeCount >= employeeCapacity) {
        int newCapacity = employeeCapacity * 2;
        Employee** newEmployees = new Employee*[newCapacity];
        
        for (int i = 0; i < employeeCount; i++) {
            newEmployees[i] = employees[i];
        }
        for (int i = employeeCount; i < newCapacity; i++) {
            newEmployees[i] = nullptr;
        }
        
        delete[] employees;
        employees = newEmployees;
        employeeCapacity = newCapacity;
    }
    
    employees[employeeCount++] = employee;
}

void Manager::removeEmployee(int employeeId) {
    for (int i = 0; i < employeeCount; i++) {
        if (employees[i] && employees[i]->getEmployeeId() == employeeId) {
            for (int j = i; j < employeeCount - 1; j++) {
                employees[j] = employees[j + 1];
            }
            employees[--employeeCount] = nullptr;
            break;
        }
    }
}

void Manager::displayEmployees() const {
    std::cout << "\n=== Restaurant Employees ===" << std::endl;
    if (employeeCount == 0) {
        std::cout << "No employees." << std::endl;
        return;
    }
    
    for (int i = 0; i < employeeCount; i++) {
        if (employees[i]) {
            std::cout << "\nEmployee " << (i + 1) << ":" << std::endl;
            employees[i]->displayInfo();
        }
    }
}

void Manager::performDuty() {
    std::cout << "Manager " << getUsername() << " is managing restaurant " << restaurantId << std::endl;
    std::cout << "Managing " << menuItemCount << " menu items and " << employeeCount << " employees." << std::endl;
}

void Manager::displayInfo() const {
    Employee::displayInfo();
    std::cout << "Restaurant ID: " << restaurantId << std::endl;
    std::cout << "Menu Items Managed: " << menuItemCount << std::endl;
    std::cout << "Employees Managed: " << employeeCount << std::endl;
}

