#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <filesystem>
#include <vector>

namespace Utils {
    // Console colors (Windows compatible)
    void setConsoleColor(int color);
    void resetConsoleColor();
    
    // Formatting
    std::string formatCurrency(double amount);
    std::string formatPercent(double percent);
    std::string formatQuantity(double quantity);
    
    // Input helpers
    void clearScreen();
    void pauseScreen();
    std::string getInput(const std::string& prompt);
    double getDoubleInput(const std::string& prompt);
    int getIntInput(const std::string& prompt);
    bool getYesNoInput(const std::string& prompt);
    
    // File system
    bool ensureDirectoryExists(const std::string& path);
    std::string getDataDirectory();
    
    // String utilities
    std::string toUpperCase(const std::string& str);
    std::string trim(const std::string& str);
    std::vector<std::string> split(const std::string& str, char delimiter);
}

// Console color codes
enum ConsoleColor {
    COLOR_DEFAULT = 7,
    COLOR_GREEN = 10,
    COLOR_RED = 12,
    COLOR_YELLOW = 14,
    COLOR_CYAN = 11,
    COLOR_WHITE = 15
};

#endif // UTILS_H

