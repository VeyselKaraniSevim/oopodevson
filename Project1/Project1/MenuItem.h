#ifndef MENUITEM_H
#define MENUITEM_H

class MenuItem {
protected:
    int itemId;
    char* name;
    double price;
    char* description;
    static int nextItemId;

public:
    MenuItem(const char* name, double price, const char* description);
    virtual ~MenuItem();
    
    // Copy constructor
    MenuItem(const MenuItem& other);
    
    // Assignment operator
    MenuItem& operator=(const MenuItem& other);
    
    // Getter functions
    int getItemId() const;
    const char* getName() const;
    double getPrice() const;
    const char* getDescription() const;
    
    // Setter functions
    void setName(const char* name);
    void setPrice(double price);
    void setDescription(const char* description);
    
    // Pure virtual functions - makes MenuItem abstract
    virtual void showItem() const = 0;
    virtual double calculateDiscount() const = 0;
    
    // Virtual function
    virtual void displayInfo() const;
};

#endif // MENUITEM_H

