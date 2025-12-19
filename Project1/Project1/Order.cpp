#include "Order.h"
#include <iostream>
#include <cstring>

int Order::nextOrderId = 10000;

Order::Order(int customerId, int restaurantId)
    : orderId(nextOrderId++), customerId(customerId), restaurantId(restaurantId),
      itemCount(0), itemCapacity(10), totalAmount(0.0), status(OrderStatus::PENDING) {
    items = new MenuItem*[itemCapacity];
    quantities = new int[itemCapacity];
    
    for (int i = 0; i < itemCapacity; i++) {
        items[i] = nullptr;
        quantities[i] = 0;
    }
}

Order::~Order() {
    // Note: We don't delete MenuItem pointers here as they are owned by Restaurant
    delete[] items;
    delete[] quantities;
}

Order::Order(const Order& other) : orderId(other.orderId), customerId(other.customerId),
                                    restaurantId(other.restaurantId), itemCount(other.itemCount),
                                    itemCapacity(other.itemCapacity), totalAmount(other.totalAmount),
                                    status(other.status) {
    items = new MenuItem*[itemCapacity];
    quantities = new int[itemCapacity];
    
    for (int i = 0; i < itemCount; i++) {
        items[i] = other.items[i]; // Shallow copy - items are owned by Restaurant
        quantities[i] = other.quantities[i];
    }
    for (int i = itemCount; i < itemCapacity; i++) {
        items[i] = nullptr;
        quantities[i] = 0;
    }
}

Order& Order::operator=(const Order& other) {
    if (this != &other) {
        delete[] items;
        delete[] quantities;
        
        orderId = other.orderId;
        customerId = other.customerId;
        restaurantId = other.restaurantId;
        itemCount = other.itemCount;
        itemCapacity = other.itemCapacity;
        totalAmount = other.totalAmount;
        status = other.status;
        
        items = new MenuItem*[itemCapacity];
        quantities = new int[itemCapacity];
        
        for (int i = 0; i < itemCount; i++) {
            items[i] = other.items[i];
            quantities[i] = other.quantities[i];
        }
        for (int i = itemCount; i < itemCapacity; i++) {
            items[i] = nullptr;
            quantities[i] = 0;
        }
    }
    return *this;
}

int Order::getOrderId() const {
    return orderId;
}

int Order::getCustomerId() const {
    return customerId;
}

int Order::getRestaurantId() const {
    return restaurantId;
}

double Order::getTotalAmount() const {
    return totalAmount;
}

OrderStatus Order::getStatus() const {
    return status;
}

int Order::getItemCount() const {
    return itemCount;
}

void Order::setStatus(OrderStatus status) {
    this->status = status;
}

void Order::addItem(MenuItem* item, int quantity) {
    if (item == nullptr || quantity <= 0) {
        return;
    }
    
    // Check if item already exists in order
    for (int i = 0; i < itemCount; i++) {
        if (items[i] && items[i]->getItemId() == item->getItemId()) {
            quantities[i] += quantity;
            calculateTotal();
            return;
        }
    }
    
    // Add new item
    if (itemCount >= itemCapacity) {
        int newCapacity = itemCapacity * 2;
        MenuItem** newItems = new MenuItem*[newCapacity];
        int* newQuantities = new int[newCapacity];
        
        for (int i = 0; i < itemCount; i++) {
            newItems[i] = items[i];
            newQuantities[i] = quantities[i];
        }
        for (int i = itemCount; i < newCapacity; i++) {
            newItems[i] = nullptr;
            newQuantities[i] = 0;
        }
        
        delete[] items;
        delete[] quantities;
        
        items = newItems;
        quantities = newQuantities;
        itemCapacity = newCapacity;
    }
    
    items[itemCount] = item;
    quantities[itemCount] = quantity;
    itemCount++;
    
    calculateTotal();
}

void Order::removeItem(int itemId) {
    for (int i = 0; i < itemCount; i++) {
        if (items[i] && items[i]->getItemId() == itemId) {
            for (int j = i; j < itemCount - 1; j++) {
                items[j] = items[j + 1];
                quantities[j] = quantities[j + 1];
            }
            items[--itemCount] = nullptr;
            quantities[itemCount] = 0;
            calculateTotal();
            break;
        }
    }
}

void Order::calculateTotal() {
    totalAmount = 0.0;
    for (int i = 0; i < itemCount; i++) {
        if (items[i]) {
            double itemPrice = items[i]->getPrice() - items[i]->calculateDiscount();
            totalAmount += itemPrice * quantities[i];
        }
    }
}

void Order::displayOrder() const {
    std::cout << "\n=== Order Details ===" << std::endl;
    std::cout << "Order ID: " << orderId << std::endl;
    std::cout << "Customer ID: " << customerId << std::endl;
    std::cout << "Restaurant ID: " << restaurantId << std::endl;
    std::cout << "Status: " << getStatusString() << std::endl;
    std::cout << "\nItems:" << std::endl;
    
    if (itemCount == 0) {
        std::cout << "  No items in order." << std::endl;
    } else {
        for (int i = 0; i < itemCount; i++) {
            if (items[i]) {
                std::cout << "  " << (i + 1) << ". ";
                items[i]->showItem();
                std::cout << "     Quantity: " << quantities[i] << std::endl;
                double itemPrice = items[i]->getPrice() - items[i]->calculateDiscount();
                std::cout << "     Subtotal: " << (itemPrice * quantities[i]) << " TL" << std::endl;
            }
        }
    }
    
    std::cout << "\nTotal Amount: " << totalAmount << " TL" << std::endl;
}

const char* Order::getStatusString() const {
    switch (status) {
        case OrderStatus::PENDING:
            return "Pending";
        case OrderStatus::PREPARING:
            return "Preparing";
        case OrderStatus::READY:
            return "Ready";
        case OrderStatus::OUT_FOR_DELIVERY:
            return "Out for Delivery";
        case OrderStatus::DELIVERED:
            return "Delivered";
        case OrderStatus::CANCELLED:
            return "Cancelled";
        default:
            return "Unknown";
    }
}

