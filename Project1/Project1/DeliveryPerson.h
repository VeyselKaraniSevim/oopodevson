#ifndef DELIVERYPERSON_H
#define DELIVERYPERSON_H

#include "Employee.h"
#include "Order.h"

class DeliveryPerson : public Employee {
private:
    Order** assignedOrders;
    int orderCount;
    int orderCapacity;
    char* vehicleType;
    bool isAvailable;

public:
    DeliveryPerson(const char* username, const char* password, const char* email,
                   double salary, const char* vehicleType);
    ~DeliveryPerson();
    
    // Copy constructor
    DeliveryPerson(const DeliveryPerson& other);
    
    // Assignment operator
    DeliveryPerson& operator=(const DeliveryPerson& other);
    
    // Getter functions
    const char* getVehicleType() const;
    bool getIsAvailable() const;
    int getOrderCount() const;
    
    // Setter functions
    void setVehicleType(const char* vehicleType);
    void setIsAvailable(bool isAvailable);
    
    // Order management
    void assignOrder(Order* order);
    void completeDelivery(int orderId);
    void displayAssignedOrders() const;
    
    // Override pure virtual function
    void performDuty() override;
    
    // Override virtual function
    void displayInfo() const override;
};

#endif // DELIVERYPERSON_H

