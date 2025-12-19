#ifndef RESTAURANT_H
#define RESTAURANT_H

#include "MenuItem.h"
#include "Order.h"
#include "Manager.h"

class Restaurant {
private:
    int restaurantId;
    char* name;
    char* address;
    char* phoneNumber;
    MenuItem** menuItems;
    int menuItemCount;
    int menuItemCapacity;
    Order** orders;
    int orderCount;
    int orderCapacity;
    Manager* manager;
    static int nextRestaurantId;

public:
    Restaurant(const char* name, const char* address, const char* phoneNumber);
    ~Restaurant();
    
    // Copy constructor
    Restaurant(const Restaurant& other);
    
    // Assignment operator
    Restaurant& operator=(const Restaurant& other);
    
    // Getter functions
    int getRestaurantId() const;
    const char* getName() const;
    const char* getAddress() const;
    const char* getPhoneNumber() const;
    int getMenuItemCount() const;
    int getOrderCount() const;
    Manager* getManager() const;
    MenuItem* getMenuItem(int index) const;
    MenuItem* findMenuItemById(int itemId) const;
    
    // Setter functions
    void setName(const char* name);
    void setAddress(const char* address);
    void setPhoneNumber(const char* phoneNumber);
    void setManager(Manager* manager);
    
    // Menu management
    void addMenuItem(MenuItem* item);
    void removeMenuItem(int itemId);
    void displayMenu() const;
    
    // Order management
    void addOrder(Order* order);
    void updateOrderStatus(int orderId, OrderStatus status);
    void displayOrders() const;
    Order* findOrderById(int orderId) const;
    
    // Display functions
    void displayInfo() const;
};

#endif // RESTAURANT_H

