#include "Portfolio.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <sstream>

Portfolio::Portfolio() : username(""), cashBalance(0.0) {}

Portfolio::Portfolio(const std::string& username) : username(username), cashBalance(10000.0) {
    load();
}

std::string Portfolio::getPortfolioFilePath(const std::string& username) {
    return Utils::getDataDirectory() + "/portfolio_" + username + ".dat";
}

void Portfolio::addCash(double amount) {
    if (amount > 0) {
        cashBalance += amount;
    }
}

bool Portfolio::withdrawCash(double amount) {
    if (amount > 0 && amount <= cashBalance) {
        cashBalance -= amount;
        return true;
    }
    return false;
}

void Portfolio::addHolding(const std::string& symbol, double quantity, double price) {
    if (holdings.find(symbol) != holdings.end()) {
        // Update average buy price
        Holding& h = holdings[symbol];
        double totalValue = h.avgBuyPrice * h.quantity + price * quantity;
        h.quantity += quantity;
        h.avgBuyPrice = totalValue / h.quantity;
    } else {
        holdings[symbol] = {symbol, quantity, price};
    }
}

bool Portfolio::removeHolding(const std::string& symbol, double quantity) {
    auto it = holdings.find(symbol);
    if (it == holdings.end() || it->second.quantity < quantity) {
        return false;
    }
    
    it->second.quantity -= quantity;
    if (it->second.quantity <= 0.00001) {
        holdings.erase(it);
    }
    return true;
}

double Portfolio::getHoldingQuantity(const std::string& symbol) const {
    auto it = holdings.find(symbol);
    return (it != holdings.end()) ? it->second.quantity : 0.0;
}

Holding* Portfolio::getHolding(const std::string& symbol) {
    auto it = holdings.find(symbol);
    return (it != holdings.end()) ? &it->second : nullptr;
}

double Portfolio::getTotalValue(const std::map<std::string, double>& prices) const {
    double total = cashBalance;
    for (const auto& [symbol, holding] : holdings) {
        auto priceIt = prices.find(symbol);
        if (priceIt != prices.end()) {
            total += holding.quantity * priceIt->second;
        }
    }
    return total;
}

bool Portfolio::save() const {
    Utils::ensureDirectoryExists(Utils::getDataDirectory());
    std::ofstream file(getPortfolioFilePath(username));
    if (!file.is_open()) return false;
    
    file << std::fixed << std::setprecision(8);
    file << "BALANCE|" << cashBalance << "\n";
    for (const auto& [symbol, holding] : holdings) {
        file << "HOLDING|" << symbol << "|" << holding.quantity << "|" << holding.avgBuyPrice << "\n";
    }
    file.close();
    return true;
}

bool Portfolio::load() {
    std::ifstream file(getPortfolioFilePath(username));
    if (!file.is_open()) {
        cashBalance = 10000.0;  // Default starting balance
        return false;
    }
    
    holdings.clear();
    std::string line;
    while (std::getline(file, line)) {
        std::vector<std::string> parts = Utils::split(line, '|');
        if (parts.empty()) continue;
        
        if (parts[0] == "BALANCE" && parts.size() >= 2) {
            cashBalance = std::stod(parts[1]);
        } else if (parts[0] == "HOLDING" && parts.size() >= 4) {
            holdings[parts[1]] = {parts[1], std::stod(parts[2]), std::stod(parts[3])};
        }
    }
    file.close();
    return true;
}

void Portfolio::display(const std::map<std::string, double>& prices) const {
    std::cout << "\n========== PORTFOLIO ==========\n";
    std::cout << "Cash Balance: " << Utils::formatCurrency(cashBalance) << "\n\n";
    
    if (holdings.empty()) {
        std::cout << "No holdings yet.\n";
    } else {
        std::cout << std::left << std::setw(10) << "Symbol" 
                  << std::right << std::setw(15) << "Quantity"
                  << std::setw(15) << "Avg Cost"
                  << std::setw(15) << "Current"
                  << std::setw(15) << "Value"
                  << std::setw(12) << "P/L %\n";
        std::cout << std::string(82, '-') << "\n";
        
        double totalHoldingsValue = 0;
        for (const auto& [symbol, h] : holdings) {
            double currentPrice = prices.count(symbol) ? prices.at(symbol) : h.avgBuyPrice;
            double value = h.quantity * currentPrice;
            double plPercent = ((currentPrice - h.avgBuyPrice) / h.avgBuyPrice) * 100;
            totalHoldingsValue += value;
            
            std::cout << std::left << std::setw(10) << symbol
                      << std::right << std::setw(15) << Utils::formatQuantity(h.quantity)
                      << std::setw(15) << Utils::formatCurrency(h.avgBuyPrice)
                      << std::setw(15) << Utils::formatCurrency(currentPrice)
                      << std::setw(15) << Utils::formatCurrency(value)
                      << std::setw(12) << Utils::formatPercent(plPercent) << "\n";
        }
        std::cout << std::string(82, '-') << "\n";
        std::cout << "Holdings Value: " << Utils::formatCurrency(totalHoldingsValue) << "\n";
    }
    
    std::cout << "\nTotal Portfolio Value: " << Utils::formatCurrency(getTotalValue(prices)) << "\n";
    std::cout << "================================\n";
}

