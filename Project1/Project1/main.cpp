#include <iostream>
#include <cstring>
#include "User.h"
#include "Customer.h"
#include "Employee.h"
#include "DeliveryPerson.h"
#include "Manager.h"
#include "MenuItem.h"
#include "FoodItem.h"
#include "DrinkItem.h"
#include "Restaurant.h"
#include "Order.h"

// Global system data
Restaurant** restaurants = nullptr;
int restaurantCount = 0;
int restaurantCapacity = 5;

Customer** customers = nullptr;
int customerCount = 0;
int customerCapacity = 10;

Employee** employees = nullptr;
int employeeCount = 0;
int employeeCapacity = 10;

Customer* currentCustomer = nullptr;
Manager* currentManager = nullptr;
DeliveryPerson* currentDeliveryPerson = nullptr;

// Function declarations
void initializeSystem();
void cleanupSystem();
void displayMainMenu();
void customerMenu();
void managerMenu();
void deliveryPersonMenu();
void listRestaurants();
void viewRestaurantMenu(int restaurantIndex);
void createOrder(int restaurantIndex);
void manageMenu();
void manageEmployees();
void viewDeliveryOrders();

int main() {
    initializeSystem();
    
    int choice;
    bool running = true;
    
    while (running) {
        displayMainMenu();
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1:
                customerMenu();
                break;
            case 2:
                managerMenu();
                break;
            case 3:
                deliveryPersonMenu();
                break;
            case 4:
                listRestaurants();
                break;
            case 5:
                running = false;
                std::cout << "Exiting system..." << std::endl;
                break;
            default:
                std::cout << "Invalid choice! Please try again." << std::endl;
        }
    }
    
    cleanupSystem();
    return 0;
}

void initializeSystem() {
    // Initialize arrays
    restaurants = new Restaurant*[restaurantCapacity];
    customers = new Customer*[customerCapacity];
    employees = new Employee*[employeeCapacity];
    
    for (int i = 0; i < restaurantCapacity; i++) {
        restaurants[i] = nullptr;
    }
    for (int i = 0; i < customerCapacity; i++) {
        customers[i] = nullptr;
    }
    for (int i = 0; i < employeeCapacity; i++) {
        employees[i] = nullptr;
    }
    
    // Create sample restaurants
    restaurants[restaurantCount++] = new Restaurant("Pizza Palace", "123 Main St", "555-0101");
    restaurants[restaurantCount++] = new Restaurant("Burger House", "456 Oak Ave", "555-0102");
    restaurants[restaurantCount++] = new Restaurant("Sushi Express", "789 Pine Rd", "555-0103");
    
    // Create sample menu items for first restaurant
    Restaurant* r1 = restaurants[0];
    r1->addMenuItem(new FoodItem("Margherita Pizza", 12.99, "Classic tomato and mozzarella", 280, "Main Course", true));
    r1->addMenuItem(new FoodItem("Pepperoni Pizza", 14.99, "Pepperoni and cheese", 320, "Main Course", false));
    r1->addMenuItem(new DrinkItem("Cola", 2.99, "Refreshing cola drink", 330, false, "Soft Drink"));
    r1->addMenuItem(new DrinkItem("Orange Juice", 3.49, "Fresh orange juice", 250, false, "Juice"));
    
    // Create sample menu items for second restaurant
    Restaurant* r2 = restaurants[1];
    r2->addMenuItem(new FoodItem("Classic Burger", 8.99, "Beef patty with lettuce and tomato", 450, "Main Course", false));
    r2->addMenuItem(new FoodItem("Veggie Burger", 7.99, "Vegetarian burger patty", 350, "Main Course", true));
    r2->addMenuItem(new DrinkItem("Milkshake", 4.99, "Creamy vanilla milkshake", 400, false, "Beverage"));
    
    // Create sample menu items for third restaurant
    Restaurant* r3 = restaurants[2];
    r3->addMenuItem(new FoodItem("Salmon Sushi", 15.99, "Fresh salmon sushi rolls", 220, "Main Course", false));
    r3->addMenuItem(new FoodItem("Vegetable Roll", 9.99, "Vegetable sushi roll", 180, "Main Course", true));
    r3->addMenuItem(new DrinkItem("Green Tea", 2.49, "Traditional green tea", 200, false, "Tea"));
    
    // Create sample customers
    customers[customerCount++] = new Customer("john_doe", "password123", "john@email.com", "100 First St", "555-1001");
    customers[customerCount++] = new Customer("jane_smith", "password456", "jane@email.com", "200 Second Ave", "555-1002");
    
    // Create sample manager
    Manager* m1 = new Manager("manager1", "mgr123", "manager@restaurant.com", 5000.0, 1);
    restaurants[0]->setManager(m1);
    employees[employeeCount++] = m1;
    
    // Create sample delivery person
    DeliveryPerson* dp1 = new DeliveryPerson("delivery1", "del123", "delivery@restaurant.com", 2500.0, "Motorcycle");
    employees[employeeCount++] = dp1;
    
    std::cout << "System initialized with sample data!" << std::endl;
}

void cleanupSystem() {
    // Delete restaurants
    for (int i = 0; i < restaurantCount; i++) {
        delete restaurants[i];
    }
    delete[] restaurants;
    
    // Delete customers
    for (int i = 0; i < customerCount; i++) {
        delete customers[i];
    }
    delete[] customers;
    
    // Delete employees
    for (int i = 0; i < employeeCount; i++) {
        delete employees[i];
    }
    delete[] employees;
}

void displayMainMenu() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "   RESTAURANT MANAGEMENT SYSTEM" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "1. Customer Login" << std::endl;
    std::cout << "2. Manager Login" << std::endl;
    std::cout << "3. Delivery Person Login" << std::endl;
    std::cout << "4. View Restaurants (Guest)" << std::endl;
    std::cout << "5. Exit" << std::endl;
    std::cout << "========================================" << std::endl;
}

void customerMenu() {
    char username[100], password[100];
    std::cout << "\n=== Customer Login ===" << std::endl;
    std::cout << "Username: ";
    std::cin.getline(username, 100);
    std::cout << "Password: ";
    std::cin.getline(password, 100);
    
    // Find customer
    currentCustomer = nullptr;
    for (int i = 0; i < customerCount; i++) {
        if (customers[i] && strcmp(customers[i]->getUsername(), username) == 0 &&
            customers[i]->verifyPassword(password)) {
            currentCustomer = customers[i];
            break;
        }
    }
    
    if (!currentCustomer) {
        std::cout << "Invalid credentials!" << std::endl;
        return;
    }
    
    std::cout << "\nWelcome, " << currentCustomer->getUsername() << "!" << std::endl;
    
    int choice;
    bool inMenu = true;
    
    while (inMenu) {
        std::cout << "\n=== Customer Menu ===" << std::endl;
        std::cout << "1. List Restaurants" << std::endl;
        std::cout << "2. View Restaurant Menu" << std::endl;
        std::cout << "3. Create Order" << std::endl;
        std::cout << "4. View My Orders" << std::endl;
        std::cout << "5. Logout" << std::endl;
        std::cout << "Enter choice: ";
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1:
                listRestaurants();
                break;
            case 2: {
                listRestaurants();
                std::cout << "Enter restaurant number: ";
                int rIndex;
                std::cin >> rIndex;
                std::cin.ignore();
                if (rIndex > 0 && rIndex <= restaurantCount) {
                    viewRestaurantMenu(rIndex - 1);
                } else {
                    std::cout << "Invalid restaurant number!" << std::endl;
                }
                break;
            }
            case 3: {
                listRestaurants();
                std::cout << "Enter restaurant number: ";
                int rIndex;
                std::cin >> rIndex;
                std::cin.ignore();
                if (rIndex > 0 && rIndex <= restaurantCount) {
                    createOrder(rIndex - 1);
                } else {
                    std::cout << "Invalid restaurant number!" << std::endl;
                }
                break;
            }
            case 4:
                if (currentCustomer) {
                    currentCustomer->displayOrders();
                }
                break;
            case 5:
                inMenu = false;
                currentCustomer = nullptr;
                std::cout << "Logged out." << std::endl;
                break;
            default:
                std::cout << "Invalid choice!" << std::endl;
        }
    }
}

void managerMenu() {
    char username[100], password[100];
    std::cout << "\n=== Manager Login ===" << std::endl;
    std::cout << "Username: ";
    std::cin.getline(username, 100);
    std::cout << "Password: ";
    std::cin.getline(password, 100);
    
    // Find manager
    currentManager = nullptr;
    for (int i = 0; i < employeeCount; i++) {
        Manager* m = dynamic_cast<Manager*>(employees[i]);
        if (m && strcmp(m->getUsername(), username) == 0 && m->verifyPassword(password)) {
            currentManager = m;
            break;
        }
    }
    
    if (!currentManager) {
        std::cout << "Invalid credentials!" << std::endl;
        return;
    }
    
    std::cout << "\nWelcome, Manager " << currentManager->getUsername() << "!" << std::endl;
    
    int choice;
    bool inMenu = true;
    
    while (inMenu) {
        std::cout << "\n=== Manager Menu ===" << std::endl;
        std::cout << "1. Manage Menu" << std::endl;
        std::cout << "2. Manage Employees" << std::endl;
        std::cout << "3. View Restaurant Info" << std::endl;
        std::cout << "4. View Orders" << std::endl;
        std::cout << "5. Logout" << std::endl;
        std::cout << "Enter choice: ";
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1:
                manageMenu();
                break;
            case 2:
                manageEmployees();
                break;
            case 3: {
                Restaurant* r = restaurants[currentManager->getRestaurantId() - 1];
                if (r) {
                    r->displayInfo();
                }
                break;
            }
            case 4: {
                Restaurant* r = restaurants[currentManager->getRestaurantId() - 1];
                if (r) {
                    r->displayOrders();
                }
                break;
            }
            case 5:
                inMenu = false;
                currentManager = nullptr;
                std::cout << "Logged out." << std::endl;
                break;
            default:
                std::cout << "Invalid choice!" << std::endl;
        }
    }
}

void deliveryPersonMenu() {
    char username[100], password[100];
    std::cout << "\n=== Delivery Person Login ===" << std::endl;
    std::cout << "Username: ";
    std::cin.getline(username, 100);
    std::cout << "Password: ";
    std::cin.getline(password, 100);
    
    // Find delivery person
    currentDeliveryPerson = nullptr;
    for (int i = 0; i < employeeCount; i++) {
        DeliveryPerson* dp = dynamic_cast<DeliveryPerson*>(employees[i]);
        if (dp && strcmp(dp->getUsername(), username) == 0 && dp->verifyPassword(password)) {
            currentDeliveryPerson = dp;
            break;
        }
    }
    
    if (!currentDeliveryPerson) {
        std::cout << "Invalid credentials!" << std::endl;
        return;
    }
    
    std::cout << "\nWelcome, " << currentDeliveryPerson->getUsername() << "!" << std::endl;
    
    int choice;
    bool inMenu = true;
    
    while (inMenu) {
        std::cout << "\n=== Delivery Person Menu ===" << std::endl;
        std::cout << "1. View Assigned Orders" << std::endl;
        std::cout << "2. Complete Delivery" << std::endl;
        std::cout << "3. Perform Duty" << std::endl;
        std::cout << "4. Logout" << std::endl;
        std::cout << "Enter choice: ";
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1:
                if (currentDeliveryPerson) {
                    currentDeliveryPerson->displayAssignedOrders();
                }
                break;
            case 2: {
                if (currentDeliveryPerson) {
                    currentDeliveryPerson->displayAssignedOrders();
                    std::cout << "Enter Order ID to complete: ";
                    int orderId;
                    std::cin >> orderId;
                    std::cin.ignore();
                    currentDeliveryPerson->completeDelivery(orderId);
                    std::cout << "Delivery completed!" << std::endl;
                }
                break;
            }
            case 3:
                if (currentDeliveryPerson) {
                    currentDeliveryPerson->performDuty();
                }
                break;
            case 4:
                inMenu = false;
                currentDeliveryPerson = nullptr;
                std::cout << "Logged out." << std::endl;
                break;
            default:
                std::cout << "Invalid choice!" << std::endl;
        }
    }
}

void listRestaurants() {
    std::cout << "\n=== Available Restaurants ===" << std::endl;
    if (restaurantCount == 0) {
        std::cout << "No restaurants available." << std::endl;
        return;
    }
    
    for (int i = 0; i < restaurantCount; i++) {
        if (restaurants[i]) {
            std::cout << "\n[" << (i + 1) << "] " << restaurants[i]->getName() << std::endl;
            std::cout << "    Address: " << restaurants[i]->getAddress() << std::endl;
            std::cout << "    Phone: " << restaurants[i]->getPhoneNumber() << std::endl;
        }
    }
}

void viewRestaurantMenu(int restaurantIndex) {
    if (restaurantIndex < 0 || restaurantIndex >= restaurantCount || !restaurants[restaurantIndex]) {
        std::cout << "Invalid restaurant!" << std::endl;
        return;
    }
    
    restaurants[restaurantIndex]->displayMenu();
}

void createOrder(int restaurantIndex) {
    if (restaurantIndex < 0 || restaurantIndex >= restaurantCount || !restaurants[restaurantIndex]) {
        std::cout << "Invalid restaurant!" << std::endl;
        return;
    }
    
    if (!currentCustomer) {
        std::cout << "Please login as customer first!" << std::endl;
        return;
    }
    
    Restaurant* restaurant = restaurants[restaurantIndex];
    Order* order = new Order(currentCustomer->getUserId(), restaurant->getRestaurantId());
    
    std::cout << "\n=== Create Order ===" << std::endl;
    restaurant->displayMenu();
    
    bool adding = true;
    while (adding) {
        std::cout << "\nEnter menu item number to add (0 to finish): ";
        int itemNum;
        std::cin >> itemNum;
        std::cin.ignore();
        
        if (itemNum == 0) {
            adding = false;
            break;
        }
        
        if (itemNum > 0 && itemNum <= restaurant->getMenuItemCount()) {
            MenuItem* item = restaurant->getMenuItem(itemNum - 1);
            if (item) {
                std::cout << "Enter quantity: ";
                int quantity;
                std::cin >> quantity;
                std::cin.ignore();
                
                if (quantity > 0) {
                    order->addItem(item, quantity);
                    std::cout << "Added " << quantity << "x " << item->getName() << std::endl;
                }
            }
        } else {
            std::cout << "Invalid item number!" << std::endl;
        }
    }
    
    if (order->getItemCount() > 0) {
        order->setStatus(OrderStatus::PENDING);
        currentCustomer->addOrder(order);
        restaurant->addOrder(order);
        std::cout << "\nOrder created successfully! Order ID: " << order->getOrderId() << std::endl;
        order->displayOrder();
    } else {
        delete order;
        std::cout << "Order cancelled (no items)." << std::endl;
    }
}

void manageMenu() {
    if (!currentManager) {
        return;
    }
    
    Restaurant* r = restaurants[currentManager->getRestaurantId() - 1];
    if (!r) {
        return;
    }
    
    int choice;
    bool inMenu = true;
    
    while (inMenu) {
        std::cout << "\n=== Menu Management ===" << std::endl;
        r->displayMenu();
        std::cout << "\n1. Add Food Item" << std::endl;
        std::cout << "2. Add Drink Item" << std::endl;
        std::cout << "3. Remove Item" << std::endl;
        std::cout << "4. Update Item Price" << std::endl;
        std::cout << "5. Back" << std::endl;
        std::cout << "Enter choice: ";
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1: {
                char name[100], desc[200], category[50];
                double price;
                int calories;
                bool isVeg;
                std::cout << "Food Name: ";
                std::cin.getline(name, 100);
                std::cout << "Price: ";
                std::cin >> price;
                std::cin.ignore();
                std::cout << "Description: ";
                std::cin.getline(desc, 200);
                std::cout << "Calories: ";
                std::cin >> calories;
                std::cin.ignore();
                std::cout << "Category: ";
                std::cin.getline(category, 50);
                std::cout << "Vegetarian (1=Yes, 0=No): ";
                std::cin >> isVeg;
                std::cin.ignore();
                
                FoodItem* item = new FoodItem(name, price, desc, calories, category, isVeg);
                r->addMenuItem(item);
                currentManager->addMenuItem(item);
                std::cout << "Food item added!" << std::endl;
                break;
            }
            case 2: {
                char name[100], desc[200], type[50];
                double price;
                int volume;
                bool isAlc;
                std::cout << "Drink Name: ";
                std::cin.getline(name, 100);
                std::cout << "Price: ";
                std::cin >> price;
                std::cin.ignore();
                std::cout << "Description: ";
                std::cin.getline(desc, 200);
                std::cout << "Volume (ml): ";
                std::cin >> volume;
                std::cin.ignore();
                std::cout << "Alcoholic (1=Yes, 0=No): ";
                std::cin >> isAlc;
                std::cin.ignore();
                std::cout << "Drink Type: ";
                std::cin.getline(type, 50);
                
                DrinkItem* item = new DrinkItem(name, price, desc, volume, isAlc, type);
                r->addMenuItem(item);
                currentManager->addMenuItem(item);
                std::cout << "Drink item added!" << std::endl;
                break;
            }
            case 3: {
                std::cout << "Enter Item ID to remove: ";
                int itemId;
                std::cin >> itemId;
                std::cin.ignore();
                r->removeMenuItem(itemId);
                currentManager->removeMenuItem(itemId);
                std::cout << "Item removed!" << std::endl;
                break;
            }
            case 4: {
                std::cout << "Enter Item ID: ";
                int itemId;
                std::cin >> itemId;
                std::cin.ignore();
                std::cout << "Enter new price: ";
                double newPrice;
                std::cin >> newPrice;
                std::cin.ignore();
                currentManager->updateMenuItemPrice(itemId, newPrice);
                break;
            }
            case 5:
                inMenu = false;
                break;
            default:
                std::cout << "Invalid choice!" << std::endl;
        }
    }
}

void manageEmployees() {
    if (!currentManager) {
        return;
    }
    
    int choice;
    bool inMenu = true;
    
    while (inMenu) {
        std::cout << "\n=== Employee Management ===" << std::endl;
        currentManager->displayEmployees();
        std::cout << "\n1. Add Delivery Person" << std::endl;
        std::cout << "2. Remove Employee" << std::endl;
        std::cout << "3. Back" << std::endl;
        std::cout << "Enter choice: ";
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1: {
                char username[100], password[100], email[100], vehicle[50];
                double salary;
                std::cout << "Username: ";
                std::cin.getline(username, 100);
                std::cout << "Password: ";
                std::cin.getline(password, 100);
                std::cout << "Email: ";
                std::cin.getline(email, 100);
                std::cout << "Salary: ";
                std::cin >> salary;
                std::cin.ignore();
                std::cout << "Vehicle Type: ";
                std::cin.getline(vehicle, 50);
                
                DeliveryPerson* dp = new DeliveryPerson(username, password, email, salary, vehicle);
                currentManager->addEmployee(dp);
                if (employeeCount < employeeCapacity) {
                    employees[employeeCount++] = dp;
                }
                std::cout << "Delivery person added!" << std::endl;
                break;
            }
            case 2: {
                std::cout << "Enter Employee ID to remove: ";
                int empId;
                std::cin >> empId;
                std::cin.ignore();
                currentManager->removeEmployee(empId);
                std::cout << "Employee removed!" << std::endl;
                break;
            }
            case 3:
                inMenu = false;
                break;
            default:
                std::cout << "Invalid choice!" << std::endl;
        }
    }
}

