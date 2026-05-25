#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include <string>
#include <map>
#include <vector>
#include <fstream>

struct Holding {
    std::string symbol;
    double quantity;
    double avgBuyPrice;
};

class Portfolio {
private:
    std::string username;
    double cashBalance;
    std::map<std::string, Holding> holdings;
    
    static std::string getPortfolioFilePath(const std::string& username);

public:
    Portfolio();
    Portfolio(const std::string& username);
    
    // Balance operations
    double getCashBalance() const { return cashBalance; }
    void setCashBalance(double balance) { cashBalance = balance; }
    void addCash(double amount);
    bool withdrawCash(double amount);
    
    // Holdings operations
    void addHolding(const std::string& symbol, double quantity, double price);
    bool removeHolding(const std::string& symbol, double quantity);
    double getHoldingQuantity(const std::string& symbol) const;
    Holding* getHolding(const std::string& symbol);
    const std::map<std::string, Holding>& getAllHoldings() const { return holdings; }
    
    // Portfolio value
    double getTotalValue(const std::map<std::string, double>& prices) const;
    
    // Persistence
    bool save() const;
    bool load();
    
    // Display
    void display(const std::map<std::string, double>& prices) const;
};

#endif // PORTFOLIO_H

