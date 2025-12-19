#include "DeliveryPerson.h"
#include <iostream>
#include <cstring>

DeliveryPerson::DeliveryPerson(const char* username, const char* password, const char* email,
                               double salary, const char* vehicleType)
    : Employee(username, password, email, salary, "Delivery Person"),
      orderCount(0), orderCapacity(5), isAvailable(true) {
    this->vehicleType = new char[strlen(vehicleType) + 1];
    strcpy_s(this->vehicleType, strlen(vehicleType) + 1, vehicleType);
    
    assignedOrders = new Order*[orderCapacity];
    for (int i = 0; i < orderCapacity; i++) {
        assignedOrders[i] = nullptr;
    }
}

DeliveryPerson::~DeliveryPerson() {
    delete[] vehicleType;
    // Note: We don't delete Order pointers as they are owned by Customer/Restaurant
    delete[] assignedOrders;
}

DeliveryPerson::DeliveryPerson(const DeliveryPerson& other) : Employee(other),
                                                               orderCount(other.orderCount),
                                                               orderCapacity(other.orderCapacity),
                                                               isAvailable(other.isAvailable) {
    vehicleType = new char[strlen(other.vehicleType) + 1];
    strcpy_s(vehicleType, strlen(other.vehicleType) + 1, other.vehicleType);
    
    assignedOrders = new Order*[orderCapacity];
    for (int i = 0; i < orderCount; i++) {
        assignedOrders[i] = other.assignedOrders[i];
    }
    for (int i = orderCount; i < orderCapacity; i++) {
        assignedOrders[i] = nullptr;
    }
}

DeliveryPerson& DeliveryPerson::operator=(const DeliveryPerson& other) {
    if (this != &other) {
        Employee::operator=(other);
        
        delete[] vehicleType;
        delete[] assignedOrders;
        
        orderCount = other.orderCount;
        orderCapacity = other.orderCapacity;
        isAvailable = other.isAvailable;
        
        vehicleType = new char[strlen(other.vehicleType) + 1];
        strcpy_s(vehicleType, strlen(other.vehicleType) + 1, other.vehicleType);
        
        assignedOrders = new Order*[orderCapacity];
        for (int i = 0; i < orderCount; i++) {
            assignedOrders[i] = other.assignedOrders[i];
        }
        for (int i = orderCount; i < orderCapacity; i++) {
            assignedOrders[i] = nullptr;
        }
    }
    return *this;
}

const char* DeliveryPerson::getVehicleType() const {
    return vehicleType;
}

bool DeliveryPerson::getIsAvailable() const {
    return isAvailable;
}

int DeliveryPerson::getOrderCount() const {
    return orderCount;
}

void DeliveryPerson::setVehicleType(const char* vehicleType) {
    delete[] this->vehicleType;
    this->vehicleType = new char[strlen(vehicleType) + 1];
    strcpy_s(this->vehicleType, strlen(vehicleType) + 1, vehicleType);
}

void DeliveryPerson::setIsAvailable(bool isAvailable) {
    this->isAvailable = isAvailable;
}

void DeliveryPerson::assignOrder(Order* order) {
    if (order == nullptr || !isAvailable) {
        return;
    }
    
    if (orderCount >= orderCapacity) {
        int newCapacity = orderCapacity * 2;
        Order** newOrders = new Order*[newCapacity];
        
        for (int i = 0; i < orderCount; i++) {
            newOrders[i] = assignedOrders[i];
        }
        for (int i = orderCount; i < newCapacity; i++) {
            newOrders[i] = nullptr;
        }
        
        delete[] assignedOrders;
        assignedOrders = newOrders;
        orderCapacity = newCapacity;
    }
    
    assignedOrders[orderCount++] = order;
    order->setStatus(OrderStatus::OUT_FOR_DELIVERY);
    
    if (orderCount >= 3) {
        isAvailable = false; // Too many orders, mark as unavailable
    }
}

void DeliveryPerson::completeDelivery(int orderId) {
    for (int i = 0; i < orderCount; i++) {
        if (assignedOrders[i] && assignedOrders[i]->getOrderId() == orderId) {
            assignedOrders[i]->setStatus(OrderStatus::DELIVERED);
            
            // Remove from assigned orders
            for (int j = i; j < orderCount - 1; j++) {
                assignedOrders[j] = assignedOrders[j + 1];
            }
            assignedOrders[--orderCount] = nullptr;
            
            if (orderCount < 3) {
                isAvailable = true;
            }
            break;
        }
    }
}

void DeliveryPerson::displayAssignedOrders() const {
    std::cout << "\n=== Assigned Delivery Orders ===" << std::endl;
    if (orderCount == 0) {
        std::cout << "No orders assigned." << std::endl;
        return;
    }
    
    for (int i = 0; i < orderCount; i++) {
        if (assignedOrders[i]) {
            std::cout << "\nOrder " << (i + 1) << ":" << std::endl;
            assignedOrders[i]->displayOrder();
        }
    }
}

void DeliveryPerson::performDuty() {
    std::cout << "Delivery Person " << getUsername() << " is delivering orders..." << std::endl;
    displayAssignedOrders();
}

void DeliveryPerson::displayInfo() const {
    Employee::displayInfo();
    std::cout << "Vehicle Type: " << vehicleType << std::endl;
    std::cout << "Available: " << (isAvailable ? "Yes" : "No") << std::endl;
    std::cout << "Active Deliveries: " << orderCount << std::endl;
}

