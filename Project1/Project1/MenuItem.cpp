#include "MenuItem.h"
#include <iostream>
#include <cstring>

int MenuItem::nextItemId = 1;

MenuItem::MenuItem(const char* name, double price, const char* description)
    : itemId(nextItemId++), price(price) {
    this->name = new char[strlen(name) + 1];
    strcpy_s(this->name, strlen(name) + 1, name);
    
    this->description = new char[strlen(description) + 1];
    strcpy_s(this->description, strlen(description) + 1, description);
}

MenuItem::~MenuItem() {
    delete[] name;
    delete[] description;
}

MenuItem::MenuItem(const MenuItem& other) : itemId(other.itemId), price(other.price) {
    name = new char[strlen(other.name) + 1];
    strcpy_s(name, strlen(other.name) + 1, other.name);
    
    description = new char[strlen(other.description) + 1];
    strcpy_s(description, strlen(other.description) + 1, other.description);
}

MenuItem& MenuItem::operator=(const MenuItem& other) {
    if (this != &other) {
        delete[] name;
        delete[] description;
        
        itemId = other.itemId;
        price = other.price;
        
        name = new char[strlen(other.name) + 1];
        strcpy_s(name, strlen(other.name) + 1, other.name);
        
        description = new char[strlen(other.description) + 1];
        strcpy_s(description, strlen(other.description) + 1, other.description);
    }
    return *this;
}

int MenuItem::getItemId() const {
    return itemId;
}

const char* MenuItem::getName() const {
    return name;
}

double MenuItem::getPrice() const {
    return price;
}

const char* MenuItem::getDescription() const {
    return description;
}

void MenuItem::setName(const char* name) {
    delete[] this->name;
    this->name = new char[strlen(name) + 1];
    strcpy_s(this->name, strlen(name) + 1, name);
}

void MenuItem::setPrice(double price) {
    this->price = price;
}

void MenuItem::setDescription(const char* description) {
    delete[] this->description;
    this->description = new char[strlen(description) + 1];
    strcpy_s(this->description, strlen(description) + 1, description);
}

void MenuItem::displayInfo() const {
    std::cout << "Item ID: " << itemId << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Price: " << price << " TL" << std::endl;
    std::cout << "Description: " << description << std::endl;
}

