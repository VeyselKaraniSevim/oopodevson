#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "User.h"
#include "Order.h"

class Customer : public User {
private:
    Order** orders;
    int orderCount;
    int orderCapacity;
    char* address;
    char* phoneNumber;

public:
    Customer(const char* username, const char* password, const char* email, 
             const char* address, const char* phoneNumber);
    ~Customer();
    
    // Copy constructor
    Customer(const Customer& other);
    
    // Assignment operator
    Customer& operator=(const Customer& other);
    
    // Getter functions
    const char* getAddress() const;
    const char* getPhoneNumber() const;
    int getOrderCount() const;
    Order* getOrder(int index) const;
    
    // Setter functions
    void setAddress(const char* address);
    void setPhoneNumber(const char* phoneNumber);
    
    // Order management
    void addOrder(Order* order);
    void removeOrder(int orderId);
    void displayOrders() const;
    
    // Override virtual function
    void displayInfo() const override;
};

#endif // CUSTOMER_H

