#include "User.h"
#include "Utils.h"
#include <iostream>
#include <algorithm>

User::User() : username(""), passwordHash(""), loggedIn(false) {}

User::User(const std::string& username, const std::string& passwordHash)
    : username(username), passwordHash(passwordHash), loggedIn(false) {}

std::string User::hashPassword(const std::string& password) {
    // Simple hash for demonstration (use bcrypt/argon2 in production)
    std::hash<std::string> hasher;
    size_t hash = hasher(password + "salt_key_2024");
    std::stringstream ss;
    ss << std::hex << hash;
    return ss.str();
}

std::string User::getUsersFilePath() {
    return Utils::getDataDirectory() + "/users.dat";
}

bool User::registerUser(const std::string& username, const std::string& password) {
    if (username.empty() || password.empty()) {
        std::cout << "Username and password cannot be empty.\n";
        return false;
    }
    
    if (password.length() < 4) {
        std::cout << "Password must be at least 4 characters.\n";
        return false;
    }
    
    if (userExists(username)) {
        std::cout << "Username already exists.\n";
        return false;
    }
    
    User newUser(username, hashPassword(password));
    if (saveUser(newUser)) {
        std::cout << "Registration successful! Welcome, " << username << "!\n";
        return true;
    }
    return false;
}

User* User::login(const std::string& username, const std::string& password) {
    std::vector<User> users = loadAllUsers();
    std::string hashedPass = hashPassword(password);
    
    for (auto& user : users) {
        if (user.username == username && user.passwordHash == hashedPass) {
            User* loggedInUser = new User(user.username, user.passwordHash);
            loggedInUser->loggedIn = true;
            return loggedInUser;
        }
    }
    return nullptr;
}

void User::logout() {
    loggedIn = false;
    std::cout << "Logged out successfully.\n";
}

bool User::userExists(const std::string& username) {
    std::vector<User> users = loadAllUsers();
    for (const auto& user : users) {
        if (user.username == username) return true;
    }
    return false;
}

std::vector<User> User::loadAllUsers() {
    std::vector<User> users;
    Utils::ensureDirectoryExists(Utils::getDataDirectory());
    
    std::ifstream file(getUsersFilePath());
    if (!file.is_open()) return users;
    
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string uname, phash;
        if (std::getline(ss, uname, '|') && std::getline(ss, phash)) {
            users.emplace_back(uname, phash);
        }
    }
    file.close();
    return users;
}

bool User::saveUser(const User& user) {
    Utils::ensureDirectoryExists(Utils::getDataDirectory());
    
    std::ofstream file(getUsersFilePath(), std::ios::app);
    if (!file.is_open()) {
        std::cout << "Error: Could not save user data.\n";
        return false;
    }
    
    file << user.username << "|" << user.passwordHash << "\n";
    file.close();
    return true;
}

