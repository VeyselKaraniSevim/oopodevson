#ifndef FOODITEM_H
#define FOODITEM_H

#include "MenuItem.h"

class FoodItem : public MenuItem {
private:
    int calories;
    char* category; // e.g., "Main Course", "Appetizer", "Dessert"
    bool isVegetarian;

public:
    FoodItem(const char* name, double price, const char* description,
             int calories, const char* category, bool isVegetarian);
    ~FoodItem();
    
    // Copy constructor
    FoodItem(const FoodItem& other);
    
    // Assignment operator
    FoodItem& operator=(const FoodItem& other);
    
    // Getter functions
    int getCalories() const;
    const char* getCategory() const;
    bool getIsVegetarian() const;
    
    // Setter functions
    void setCalories(int calories);
    void setCategory(const char* category);
    void setIsVegetarian(bool isVegetarian);
    
    // Override pure virtual functions
    void showItem() const override;
    double calculateDiscount() const override;
    
    // Override virtual function
    void displayInfo() const override;
};

#endif // FOODITEM_H

