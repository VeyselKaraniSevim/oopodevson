#ifndef USER_H
#define USER_H

#include <cstring>

class User {
protected:
    char* username;
    char* password;
    char* email;
    int userId;
    static int nextUserId;

public:
    User(const char* username, const char* password, const char* email);
    virtual ~User();
    
    // Copy constructor
    User(const User& other);
    
    // Assignment operator
    User& operator=(const User& other);
    
    // Getter functions
    const char* getUsername() const;
    const char* getEmail() const;
    int getUserId() const;
    
    // Setter functions
    void setUsername(const char* username);
    void setEmail(const char* email);
    bool verifyPassword(const char* password) const;
    
    // Virtual function for polymorphism
    virtual void displayInfo() const;
};

#endif // USER_H

