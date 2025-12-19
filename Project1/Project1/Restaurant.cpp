#include "Restaurant.h"
#include "FoodItem.h"
#include "DrinkItem.h"
#include <iostream>
#include <cstring>

int Restaurant::nextRestaurantId = 1;

Restaurant::Restaurant(const char* name, const char* address, const char* phoneNumber)
    : restaurantId(nextRestaurantId++), menuItemCount(0), menuItemCapacity(20),
      orderCount(0), orderCapacity(50), manager(nullptr) {
    this->name = new char[strlen(name) + 1];
    strcpy_s(this->name, strlen(name) + 1, name);
    
    this->address = new char[strlen(address) + 1];
    strcpy_s(this->address, strlen(address) + 1, address);
    
    this->phoneNumber = new char[strlen(phoneNumber) + 1];
    strcpy_s(this->phoneNumber, strlen(phoneNumber) + 1, phoneNumber);
    
    menuItems = new MenuItem*[menuItemCapacity];
    orders = new Order*[orderCapacity];
    
    for (int i = 0; i < menuItemCapacity; i++) {
        menuItems[i] = nullptr;
    }
    for (int i = 0; i < orderCapacity; i++) {
        orders[i] = nullptr;
    }
}

Restaurant::~Restaurant() {
    delete[] name;
    delete[] address;
    delete[] phoneNumber;
    
    // Delete menu items
    for (int i = 0; i < menuItemCount; i++) {
        delete menuItems[i];
    }
    delete[] menuItems;
    
    // Note: We don't delete Order pointers as they are owned by Customer
    delete[] orders;
    
    // Note: Manager is owned by the system, not by Restaurant
}

Restaurant::Restaurant(const Restaurant& other) : restaurantId(other.restaurantId),
                                                    menuItemCount(other.menuItemCount),
                                                    menuItemCapacity(other.menuItemCapacity),
                                                    orderCount(other.orderCount),
                                                    orderCapacity(other.orderCapacity),
                                                    manager(other.manager) {
    name = new char[strlen(other.name) + 1];
    strcpy_s(name, strlen(other.name) + 1, other.name);
    
    address = new char[strlen(other.address) + 1];
    strcpy_s(address, strlen(other.address) + 1, other.address);
    
    phoneNumber = new char[strlen(other.phoneNumber) + 1];
    strcpy_s(phoneNumber, strlen(other.phoneNumber) + 1, other.phoneNumber);
    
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
    
    orders = new Order*[orderCapacity];
    for (int i = 0; i < orderCount; i++) {
        orders[i] = other.orders[i]; // Shallow copy
    }
    for (int i = orderCount; i < orderCapacity; i++) {
        orders[i] = nullptr;
    }
}

Restaurant& Restaurant::operator=(const Restaurant& other) {
    if (this != &other) {
        delete[] name;
        delete[] address;
        delete[] phoneNumber;
        
        for (int i = 0; i < menuItemCount; i++) {
            delete menuItems[i];
        }
        delete[] menuItems;
        delete[] orders;
        
        restaurantId = other.restaurantId;
        menuItemCount = other.menuItemCount;
        menuItemCapacity = other.menuItemCapacity;
        orderCount = other.orderCount;
        orderCapacity = other.orderCapacity;
        manager = other.manager;
        
        name = new char[strlen(other.name) + 1];
        strcpy_s(name, strlen(other.name) + 1, other.name);
        
        address = new char[strlen(other.address) + 1];
        strcpy_s(address, strlen(other.address) + 1, other.address);
        
        phoneNumber = new char[strlen(other.phoneNumber) + 1];
        strcpy_s(phoneNumber, strlen(other.phoneNumber) + 1, other.phoneNumber);
        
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
        
        orders = new Order*[orderCapacity];
        for (int i = 0; i < orderCount; i++) {
            orders[i] = other.orders[i];
        }
        for (int i = orderCount; i < orderCapacity; i++) {
            orders[i] = nullptr;
        }
    }
    return *this;
}

int Restaurant::getRestaurantId() const {
    return restaurantId;
}

const char* Restaurant::getName() const {
    return name;
}

const char* Restaurant::getAddress() const {
    return address;
}

const char* Restaurant::getPhoneNumber() const {
    return phoneNumber;
}

int Restaurant::getMenuItemCount() const {
    return menuItemCount;
}

int Restaurant::getOrderCount() const {
    return orderCount;
}

Manager* Restaurant::getManager() const {
    return manager;
}

MenuItem* Restaurant::getMenuItem(int index) const {
    if (index >= 0 && index < menuItemCount) {
        return menuItems[index];
    }
    return nullptr;
}

MenuItem* Restaurant::findMenuItemById(int itemId) const {
    for (int i = 0; i < menuItemCount; i++) {
        if (menuItems[i] && menuItems[i]->getItemId() == itemId) {
            return menuItems[i];
        }
    }
    return nullptr;
}

void Restaurant::setName(const char* name) {
    delete[] this->name;
    this->name = new char[strlen(name) + 1];
    strcpy_s(this->name, strlen(name) + 1, name);
}

void Restaurant::setAddress(const char* address) {
    delete[] this->address;
    this->address = new char[strlen(address) + 1];
    strcpy_s(this->address, strlen(address) + 1, address);
}

void Restaurant::setPhoneNumber(const char* phoneNumber) {
    delete[] this->phoneNumber;
    this->phoneNumber = new char[strlen(phoneNumber) + 1];
    strcpy_s(this->phoneNumber, strlen(phoneNumber) + 1, phoneNumber);
}

void Restaurant::setManager(Manager* manager) {
    this->manager = manager;
}

void Restaurant::addMenuItem(MenuItem* item) {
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

void Restaurant::removeMenuItem(int itemId) {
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

void Restaurant::displayMenu() const {
    std::cout << "\n=== " << name << " Menu ===" << std::endl;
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

void Restaurant::addOrder(Order* order) {
    if (order == nullptr) {
        return;
    }
    
    if (orderCount >= orderCapacity) {
        int newCapacity = orderCapacity * 2;
        Order** newOrders = new Order*[newCapacity];
        
        for (int i = 0; i < orderCount; i++) {
            newOrders[i] = orders[i];
        }
        for (int i = orderCount; i < newCapacity; i++) {
            newOrders[i] = nullptr;
        }
        
        delete[] orders;
        orders = newOrders;
        orderCapacity = newCapacity;
    }
    
    orders[orderCount++] = order;
}

void Restaurant::updateOrderStatus(int orderId, OrderStatus status) {
    Order* order = findOrderById(orderId);
    if (order) {
        order->setStatus(status);
    }
}

void Restaurant::displayOrders() const {
    std::cout << "\n=== Restaurant Orders ===" << std::endl;
    if (orderCount == 0) {
        std::cout << "No orders." << std::endl;
        return;
    }
    
    for (int i = 0; i < orderCount; i++) {
        if (orders[i]) {
            std::cout << "\nOrder " << (i + 1) << ":" << std::endl;
            orders[i]->displayOrder();
        }
    }
}

Order* Restaurant::findOrderById(int orderId) const {
    for (int i = 0; i < orderCount; i++) {
        if (orders[i] && orders[i]->getOrderId() == orderId) {
            return orders[i];
        }
    }
    return nullptr;
}

void Restaurant::displayInfo() const {
    std::cout << "\n=== Restaurant Information ===" << std::endl;
    std::cout << "Restaurant ID: " << restaurantId << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Address: " << address << std::endl;
    std::cout << "Phone: " << phoneNumber << std::endl;
    std::cout << "Menu Items: " << menuItemCount << std::endl;
    std::cout << "Active Orders: " << orderCount << std::endl;
    if (manager) {
        std::cout << "Manager: " << manager->getUsername() << std::endl;
    }
}

