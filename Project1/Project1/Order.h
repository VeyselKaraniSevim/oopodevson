#ifndef ORDER_H
#define ORDER_H

#include "MenuItem.h"

enum class OrderStatus {
    PENDING,
    PREPARING,
    READY,
    OUT_FOR_DELIVERY,
    DELIVERED,
    CANCELLED
};

class Order {
private:
    int orderId;
    int customerId;
    int restaurantId;
    MenuItem** items;
    int* quantities;
    int itemCount;
    int itemCapacity;
    double totalAmount;
    OrderStatus status;
    static int nextOrderId;

public:
    Order(int customerId, int restaurantId);
    ~Order();
    
    // Copy constructor
    Order(const Order& other);
    
    // Assignment operator
    Order& operator=(const Order& other);
    
    // Getter functions
    int getOrderId() const;
    int getCustomerId() const;
    int getRestaurantId() const;
    double getTotalAmount() const;
    OrderStatus getStatus() const;
    int getItemCount() const;
    
    // Setter functions
    void setStatus(OrderStatus status);
    
    // Order management
    void addItem(MenuItem* item, int quantity);
    void removeItem(int itemId);
    void calculateTotal();
    void displayOrder() const;
    
    const char* getStatusString() const;
};

#endif // ORDER_H

