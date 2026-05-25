#include "TradingEngine.h"
#include "Utils.h"
#include <iostream>

TradingEngine::TradingEngine(Market& market, Portfolio& portfolio, TransactionHistory& history)
    : market(market), portfolio(portfolio), history(history) {}

bool TradingEngine::validateSymbol(const std::string& symbol) const {
    return market.getPrice(symbol) > 0;
}

bool TradingEngine::validateQuantity(double quantity) const {
    return quantity > 0;
}

bool TradingEngine::validateBuyOrder(const std::string& symbol, double quantity, double& totalCost) const {
    double price = market.getPrice(symbol);
    if (price <= 0) return false;
    
    totalCost = price * quantity;
    return totalCost <= portfolio.getCashBalance();
}

bool TradingEngine::validateSellOrder(const std::string& symbol, double quantity) const {
    return portfolio.getHoldingQuantity(symbol) >= quantity;
}

OrderResult TradingEngine::buyAsset(const std::string& symbol, double quantity) {
    OrderResult result;
    std::string upperSymbol = Utils::toUpperCase(symbol);
    
    if (!validateQuantity(quantity)) {
        result.status = OrderStatus::INVALID_QUANTITY;
        result.message = "Invalid quantity. Must be greater than 0.";
        return result;
    }
    
    if (!validateSymbol(upperSymbol)) {
        result.status = OrderStatus::INVALID_SYMBOL;
        result.message = "Symbol '" + upperSymbol + "' not found in market.";
        return result;
    }
    
    double totalCost;
    if (!validateBuyOrder(upperSymbol, quantity, totalCost)) {
        result.status = OrderStatus::INSUFFICIENT_FUNDS;
        result.message = "Insufficient funds. Need " + Utils::formatCurrency(totalCost) + 
                        " but only have " + Utils::formatCurrency(portfolio.getCashBalance());
        return result;
    }
    
    double price = market.getPrice(upperSymbol);
    portfolio.withdrawCash(totalCost);
    portfolio.addHolding(upperSymbol, quantity, price);
    history.addBuyTransaction(upperSymbol, quantity, price);
    portfolio.save();
    
    result.status = OrderStatus::SUCCESS;
    result.executedPrice = price;
    result.totalCost = totalCost;
    result.message = "Successfully bought " + Utils::formatQuantity(quantity) + " " + 
                     upperSymbol + " at " + Utils::formatCurrency(price) + 
                     " (Total: " + Utils::formatCurrency(totalCost) + ")";
    return result;
}

OrderResult TradingEngine::sellAsset(const std::string& symbol, double quantity) {
    OrderResult result;
    std::string upperSymbol = Utils::toUpperCase(symbol);
    
    if (!validateQuantity(quantity)) {
        result.status = OrderStatus::INVALID_QUANTITY;
        result.message = "Invalid quantity. Must be greater than 0.";
        return result;
    }
    
    if (!validateSymbol(upperSymbol)) {
        result.status = OrderStatus::INVALID_SYMBOL;
        result.message = "Symbol '" + upperSymbol + "' not found in market.";
        return result;
    }
    
    if (!validateSellOrder(upperSymbol, quantity)) {
        result.status = OrderStatus::INSUFFICIENT_HOLDINGS;
        result.message = "Insufficient holdings. You have " + 
                        Utils::formatQuantity(portfolio.getHoldingQuantity(upperSymbol)) + 
                        " " + upperSymbol;
        return result;
    }
    
    double price = market.getPrice(upperSymbol);
    double totalValue = price * quantity;
    
    portfolio.removeHolding(upperSymbol, quantity);
    portfolio.addCash(totalValue);
    history.addSellTransaction(upperSymbol, quantity, price);
    portfolio.save();
    
    result.status = OrderStatus::SUCCESS;
    result.executedPrice = price;
    result.totalCost = totalValue;
    result.message = "Successfully sold " + Utils::formatQuantity(quantity) + " " + 
                     upperSymbol + " at " + Utils::formatCurrency(price) + 
                     " (Total: " + Utils::formatCurrency(totalValue) + ")";
    return result;
}

OrderResult TradingEngine::buyAssetByValue(const std::string& symbol, double dollarAmount) {
    std::string upperSymbol = Utils::toUpperCase(symbol);
    double price = market.getPrice(upperSymbol);
    
    if (price <= 0) {
        OrderResult result;
        result.status = OrderStatus::INVALID_SYMBOL;
        result.message = "Symbol not found.";
        return result;
    }
    
    double quantity = dollarAmount / price;
    return buyAsset(upperSymbol, quantity);
}

OrderResult TradingEngine::marketBuy(const std::string& symbol, double quantity) {
    return buyAsset(symbol, quantity);
}

OrderResult TradingEngine::marketSell(const std::string& symbol, double quantity) {
    return sellAsset(symbol, quantity);
}

OrderResult TradingEngine::deposit(double amount) {
    OrderResult result;
    if (amount <= 0) {
        result.status = OrderStatus::INVALID_QUANTITY;
        result.message = "Deposit amount must be positive.";
        return result;
    }
    
    portfolio.addCash(amount);
    history.addDepositTransaction(amount);
    portfolio.save();
    
    result.status = OrderStatus::SUCCESS;
    result.totalCost = amount;
    result.message = "Successfully deposited " + Utils::formatCurrency(amount);
    return result;
}

OrderResult TradingEngine::withdraw(double amount) {
    OrderResult result;
    if (amount <= 0) {
        result.status = OrderStatus::INVALID_QUANTITY;
        result.message = "Withdrawal amount must be positive.";
        return result;
    }
    
    if (amount > portfolio.getCashBalance()) {
        result.status = OrderStatus::INSUFFICIENT_FUNDS;
        result.message = "Insufficient funds for withdrawal.";
        return result;
    }
    
    portfolio.withdrawCash(amount);
    history.addWithdrawalTransaction(amount);
    portfolio.save();
    
    result.status = OrderStatus::SUCCESS;
    result.totalCost = amount;
    result.message = "Successfully withdrew " + Utils::formatCurrency(amount);
    return result;
}

std::string TradingEngine::getStatusMessage(OrderStatus status) {
    switch (status) {
        case OrderStatus::SUCCESS: return "Order executed successfully";
        case OrderStatus::INSUFFICIENT_FUNDS: return "Insufficient funds";
        case OrderStatus::INSUFFICIENT_HOLDINGS: return "Insufficient holdings";
        case OrderStatus::INVALID_SYMBOL: return "Invalid symbol";
        case OrderStatus::INVALID_QUANTITY: return "Invalid quantity";
        case OrderStatus::MARKET_CLOSED: return "Market is closed";
        case OrderStatus::ORDER_ERROR: return "Order failed";
        default: return "Unknown status";
    }
}

