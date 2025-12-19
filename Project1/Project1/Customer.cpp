#include "Customer.h"
#include <iostream>
#include <cstring>

Customer::Customer(const char* username, const char* password, const char* email,
                   const char* address, const char* phoneNumber)
    : User(username, password, email), orderCount(0), orderCapacity(5) {
    this->address = new char[strlen(address) + 1];
    strcpy_s(this->address, strlen(address) + 1, address);
    
    this->phoneNumber = new char[strlen(phoneNumber) + 1];
    strcpy_s(this->phoneNumber, strlen(phoneNumber) + 1, phoneNumber);
    
    orders = new Order*[orderCapacity];
    for (int i = 0; i < orderCapacity; i++) {
        orders[i] = nullptr;
    }
}

Customer::~Customer() {
    delete[] address;
    delete[] phoneNumber;
    
    for (int i = 0; i < orderCount; i++) {
        delete orders[i];
    }
    delete[] orders;
}

Customer::Customer(const Customer& other) : User(other), orderCount(other.orderCount), 
                                             orderCapacity(other.orderCapacity) {
    address = new char[strlen(other.address) + 1];
    strcpy_s(address, strlen(other.address) + 1, other.address);
    
    phoneNumber = new char[strlen(other.phoneNumber) + 1];
    strcpy_s(phoneNumber, strlen(other.phoneNumber) + 1, other.phoneNumber);
    
    orders = new Order*[orderCapacity];
    for (int i = 0; i < orderCount; i++) {
        orders[i] = new Order(*other.orders[i]);
    }
    for (int i = orderCount; i < orderCapacity; i++) {
        orders[i] = nullptr;
    }
}

Customer& Customer::operator=(const Customer& other) {
    if (this != &other) {
        User::operator=(other);
        
        delete[] address;
        delete[] phoneNumber;
        
        for (int i = 0; i < orderCount; i++) {
            delete orders[i];
        }
        delete[] orders;
        
        orderCount = other.orderCount;
        orderCapacity = other.orderCapacity;
        
        address = new char[strlen(other.address) + 1];
        strcpy_s(address, strlen(other.address) + 1, other.address);
        
        phoneNumber = new char[strlen(other.phoneNumber) + 1];
        strcpy_s(phoneNumber, strlen(other.phoneNumber) + 1, other.phoneNumber);
        
        orders = new Order*[orderCapacity];
        for (int i = 0; i < orderCount; i++) {
            orders[i] = new Order(*other.orders[i]);
        }
        for (int i = orderCount; i < orderCapacity; i++) {
            orders[i] = nullptr;
        }
    }
    return *this;
}

const char* Customer::getAddress() const {
    return address;
}

const char* Customer::getPhoneNumber() const {
    return phoneNumber;
}

int Customer::getOrderCount() const {
    return orderCount;
}

Order* Customer::getOrder(int index) const {
    if (index >= 0 && index < orderCount) {
        return orders[index];
    }
    return nullptr;
}

void Customer::setAddress(const char* address) {
    delete[] this->address;
    this->address = new char[strlen(address) + 1];
    strcpy_s(this->address, strlen(address) + 1, address);
}

void Customer::setPhoneNumber(const char* phoneNumber) {
    delete[] this->phoneNumber;
    this->phoneNumber = new char[strlen(phoneNumber) + 1];
    strcpy_s(this->phoneNumber, strlen(phoneNumber) + 1, phoneNumber);
}

void Customer::addOrder(Order* order) {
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

void Customer::removeOrder(int orderId) {
    for (int i = 0; i < orderCount; i++) {
        if (orders[i] && orders[i]->getOrderId() == orderId) {
            delete orders[i];
            for (int j = i; j < orderCount - 1; j++) {
                orders[j] = orders[j + 1];
            }
            orders[--orderCount] = nullptr;
            break;
        }
    }
}

void Customer::displayOrders() const {
    std::cout << "\n=== Customer Orders ===" << std::endl;
    if (orderCount == 0) {
        std::cout << "No orders found." << std::endl;
        return;
    }
    
    for (int i = 0; i < orderCount; i++) {
        if (orders[i]) {
            std::cout << "\nOrder " << (i + 1) << ":" << std::endl;
            orders[i]->displayOrder();
        }
    }
}

void Customer::displayInfo() const {
    User::displayInfo();
    std::cout << "Type: Customer" << std::endl;
    std::cout << "Address: " << address << std::endl;
    std::cout << "Phone: " << phoneNumber << std::endl;
    std::cout << "Total Orders: " << orderCount << std::endl;
}

