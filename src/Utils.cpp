#include "Utils.h"
#include <algorithm>
#include <cctype>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <cstdlib>
#endif

namespace Utils {

void setConsoleColor(int color) {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
#else
    switch(color) {
        case COLOR_GREEN: std::cout << "\033[32m"; break;
        case COLOR_RED: std::cout << "\033[31m"; break;
        case COLOR_YELLOW: std::cout << "\033[33m"; break;
        case COLOR_CYAN: std::cout << "\033[36m"; break;
        default: std::cout << "\033[0m"; break;
    }
#endif
}

void resetConsoleColor() {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, COLOR_DEFAULT);
#else
    std::cout << "\033[0m";
#endif
}

std::string formatCurrency(double amount) {
    std::ostringstream ss;
    ss << "$" << std::fixed << std::setprecision(2) << amount;
    return ss.str();
}

std::string formatPercent(double percent) {
    std::ostringstream ss;
    if (percent >= 0) {
        ss << "+";
    }
    ss << std::fixed << std::setprecision(2) << percent << "%";
    return ss.str();
}

std::string formatQuantity(double quantity) {
    std::ostringstream ss;
    if (quantity == (int)quantity) {
        ss << (int)quantity;
    } else {
        ss << std::fixed << std::setprecision(6) << quantity;
        // Remove trailing zeros
        std::string str = ss.str();
        str.erase(str.find_last_not_of('0') + 1, std::string::npos);
        if (str.back() == '.') str.pop_back();
        return str;
    }
    return ss.str();
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(10000, '\n');
    std::cin.get();
}

std::string getInput(const std::string& prompt) {
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    return trim(input);
}

double getDoubleInput(const std::string& prompt) {
    std::cout << prompt;
    double value;
    std::cin >> value;
    std::cin.ignore(10000, '\n');
    return value;
}

int getIntInput(const std::string& prompt) {
    std::cout << prompt;
    int value;
    std::cin >> value;
    std::cin.ignore(10000, '\n');
    return value;
}

bool getYesNoInput(const std::string& prompt) {
    std::string input = getInput(prompt + " (y/n): ");
    return !input.empty() && (input[0] == 'y' || input[0] == 'Y');
}

bool ensureDirectoryExists(const std::string& path) {
    try {
        if (!std::filesystem::exists(path)) {
            std::filesystem::create_directories(path);
        }
        return true;
    } catch (...) {
        return false;
    }
}

std::string getDataDirectory() {
    return "data";
}

std::string toUpperCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

std::string trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

std::vector<std::string> split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;
    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

} // namespace Utils

