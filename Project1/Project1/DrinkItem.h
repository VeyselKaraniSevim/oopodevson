#ifndef DRINKITEM_H
#define DRINKITEM_H

#include "MenuItem.h"

class DrinkItem : public MenuItem {
private:
    int volume; // in milliliters
    bool isAlcoholic;
    char* drinkType; // e.g., "Soft Drink", "Coffee", "Juice", "Alcohol"

public:
    DrinkItem(const char* name, double price, const char* description,
              int volume, bool isAlcoholic, const char* drinkType);
    ~DrinkItem();
    
    // Copy constructor
    DrinkItem(const DrinkItem& other);
    
    // Assignment operator
    DrinkItem& operator=(const DrinkItem& other);
    
    // Getter functions
    int getVolume() const;
    bool getIsAlcoholic() const;
    const char* getDrinkType() const;
    
    // Setter functions
    void setVolume(int volume);
    void setIsAlcoholic(bool isAlcoholic);
    void setDrinkType(const char* drinkType);
    
    // Override pure virtual functions
    void showItem() const override;
    double calculateDiscount() const override;
    
    // Override virtual function
    void displayInfo() const override;
};

#endif // DRINKITEM_H

