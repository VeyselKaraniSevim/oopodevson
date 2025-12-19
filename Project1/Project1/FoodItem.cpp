#include "FoodItem.h"
#include <iostream>
#include <cstring>

FoodItem::FoodItem(const char* name, double price, const char* description,
                   int calories, const char* category, bool isVegetarian)
    : MenuItem(name, price, description), calories(calories), isVegetarian(isVegetarian) {
    this->category = new char[strlen(category) + 1];
    strcpy_s(this->category, strlen(category) + 1, category);
}

FoodItem::~FoodItem() {
    delete[] category;
}

FoodItem::FoodItem(const FoodItem& other) : MenuItem(other), calories(other.calories),
                                            isVegetarian(other.isVegetarian) {
    category = new char[strlen(other.category) + 1];
    strcpy_s(category, strlen(other.category) + 1, other.category);
}

FoodItem& FoodItem::operator=(const FoodItem& other) {
    if (this != &other) {
        MenuItem::operator=(other);
        
        delete[] category;
        
        calories = other.calories;
        isVegetarian = other.isVegetarian;
        
        category = new char[strlen(other.category) + 1];
        strcpy_s(category, strlen(other.category) + 1, other.category);
    }
    return *this;
}

int FoodItem::getCalories() const {
    return calories;
}

const char* FoodItem::getCategory() const {
    return category;
}

bool FoodItem::getIsVegetarian() const {
    return isVegetarian;
}

void FoodItem::setCalories(int calories) {
    this->calories = calories;
}

void FoodItem::setCategory(const char* category) {
    delete[] this->category;
    this->category = new char[strlen(category) + 1];
    strcpy_s(this->category, strlen(category) + 1, category);
}

void FoodItem::setIsVegetarian(bool isVegetarian) {
    this->isVegetarian = isVegetarian;
}

void FoodItem::showItem() const {
    std::cout << "[FOOD] " << getName() << " - " << getPrice() << " TL";
    if (isVegetarian) {
        std::cout << " (Vegetarian)";
    }
    std::cout << std::endl;
    std::cout << "   " << getDescription() << std::endl;
    std::cout << "   Calories: " << calories << " | Category: " << category << std::endl;
}

double FoodItem::calculateDiscount() const {
    // Food items get 10% discount if vegetarian
    if (isVegetarian) {
        return getPrice() * 0.10;
    }
    return 0.0;
}

void FoodItem::displayInfo() const {
    MenuItem::displayInfo();
    std::cout << "Type: Food Item" << std::endl;
    std::cout << "Calories: " << calories << std::endl;
    std::cout << "Category: " << category << std::endl;
    std::cout << "Vegetarian: " << (isVegetarian ? "Yes" : "No") << std::endl;
    double discount = calculateDiscount();
    if (discount > 0) {
        std::cout << "Discount: " << discount << " TL" << std::endl;
        std::cout << "Final Price: " << (getPrice() - discount) << " TL" << std::endl;
    }
}

