#ifndef TRADING_ENGINE_H
#define TRADING_ENGINE_H

#include "Portfolio.h"
#include "Market.h"
#include "Transaction.h"
#include <string>

enum class OrderStatus {
    SUCCESS,
    INSUFFICIENT_FUNDS,
    INSUFFICIENT_HOLDINGS,
    INVALID_SYMBOL,
    INVALID_QUANTITY,
    MARKET_CLOSED,
    ORDER_ERROR
};

struct OrderResult {
    OrderStatus status;
    std::string message;
    double executedPrice;
    double totalCost;
};

class TradingEngine {
private:
    Market& market;
    Portfolio& portfolio;
    TransactionHistory& history;
    
    // Validation
    bool validateSymbol(const std::string& symbol) const;
    bool validateQuantity(double quantity) const;
    bool validateBuyOrder(const std::string& symbol, double quantity, double& totalCost) const;
    bool validateSellOrder(const std::string& symbol, double quantity) const;

public:
    TradingEngine(Market& market, Portfolio& portfolio, TransactionHistory& history);
    
    // Trading operations
    OrderResult buyAsset(const std::string& symbol, double quantity);
    OrderResult sellAsset(const std::string& symbol, double quantity);
    OrderResult buyAssetByValue(const std::string& symbol, double dollarAmount);
    
    // Market orders (at current price)
    OrderResult marketBuy(const std::string& symbol, double quantity);
    OrderResult marketSell(const std::string& symbol, double quantity);
    
    // Account operations
    OrderResult deposit(double amount);
    OrderResult withdraw(double amount);
    
    // Order status helpers
    static std::string getStatusMessage(OrderStatus status);
};

#endif // TRADING_ENGINE_H

