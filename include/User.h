#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <functional>

class User {
private:
    std::string username;
    std::string passwordHash;
    bool loggedIn;
    
    static std::string hashPassword(const std::string& password);
    static std::string getUsersFilePath();

public:
    User();
    User(const std::string& username, const std::string& passwordHash);
    
    // Authentication
    static bool registerUser(const std::string& username, const std::string& password);
    static User* login(const std::string& username, const std::string& password);
    void logout();
    
    // Getters
    std::string getUsername() const { return username; }
    bool isLoggedIn() const { return loggedIn; }
    
    // User data persistence
    static bool userExists(const std::string& username);
    static std::vector<User> loadAllUsers();
    static bool saveUser(const User& user);
};

#endif // USER_H

