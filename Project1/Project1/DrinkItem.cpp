#include "DrinkItem.h"
#include <iostream>
#include <cstring>

DrinkItem::DrinkItem(const char* name, double price, const char* description,
                     int volume, bool isAlcoholic, const char* drinkType)
    : MenuItem(name, price, description), volume(volume), isAlcoholic(isAlcoholic) {
    this->drinkType = new char[strlen(drinkType) + 1];
    strcpy_s(this->drinkType, strlen(drinkType) + 1, drinkType);
}

DrinkItem::~DrinkItem() {
    delete[] drinkType;
}

DrinkItem::DrinkItem(const DrinkItem& other) : MenuItem(other), volume(other.volume),
                                                isAlcoholic(other.isAlcoholic) {
    drinkType = new char[strlen(other.drinkType) + 1];
    strcpy_s(drinkType, strlen(other.drinkType) + 1, other.drinkType);
}

DrinkItem& DrinkItem::operator=(const DrinkItem& other) {
    if (this != &other) {
        MenuItem::operator=(other);
        
        delete[] drinkType;
        
        volume = other.volume;
        isAlcoholic = other.isAlcoholic;
        
        drinkType = new char[strlen(other.drinkType) + 1];
        strcpy_s(drinkType, strlen(drinkType) + 1, other.drinkType);
    }
    return *this;
}

int DrinkItem::getVolume() const {
    return volume;
}

bool DrinkItem::getIsAlcoholic() const {
    return isAlcoholic;
}

const char* DrinkItem::getDrinkType() const {
    return drinkType;
}

void DrinkItem::setVolume(int volume) {
    this->volume = volume;
}

void DrinkItem::setIsAlcoholic(bool isAlcoholic) {
    this->isAlcoholic = isAlcoholic;
}

void DrinkItem::setDrinkType(const char* drinkType) {
    delete[] this->drinkType;
    this->drinkType = new char[strlen(drinkType) + 1];
    strcpy_s(this->drinkType, strlen(drinkType) + 1, drinkType);
}

void DrinkItem::showItem() const {
    std::cout << "[DRINK] " << getName() << " - " << getPrice() << " TL";
    if (isAlcoholic) {
        std::cout << " (Alcoholic)";
    }
    std::cout << std::endl;
    std::cout << "   " << getDescription() << std::endl;
    std::cout << "   Volume: " << volume << "ml | Type: " << drinkType << std::endl;
}

double DrinkItem::calculateDiscount() const {
    // Non-alcoholic drinks get 5% discount
    if (!isAlcoholic) {
        return getPrice() * 0.05;
    }
    return 0.0;
}

void DrinkItem::displayInfo() const {
    MenuItem::displayInfo();
    std::cout << "Type: Drink Item" << std::endl;
    std::cout << "Volume: " << volume << "ml" << std::endl;
    std::cout << "Drink Type: " << drinkType << std::endl;
    std::cout << "Alcoholic: " << (isAlcoholic ? "Yes" : "No") << std::endl;
    double discount = calculateDiscount();
    if (discount > 0) {
        std::cout << "Discount: " << discount << " TL" << std::endl;
        std::cout << "Final Price: " << (getPrice() - discount) << " TL" << std::endl;
    }
}

