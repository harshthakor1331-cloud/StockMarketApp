#include "Transaction.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>

int TransactionHistory::nextId = 1;

std::string Transaction::getTypeString() const {
    switch (type) {
        case TransactionType::BUY: return "BUY";
        case TransactionType::SELL: return "SELL";
        case TransactionType::DEPOSIT: return "DEPOSIT";
        case TransactionType::WITHDRAWAL: return "WITHDRAW";
        default: return "UNKNOWN";
    }
}

std::string Transaction::getFormattedTime() const {
    char buffer[30];
    std::tm* tm_info = std::localtime(&timestamp);
    std::strftime(buffer, 30, "%Y-%m-%d %H:%M:%S", tm_info);
    return std::string(buffer);
}

TransactionHistory::TransactionHistory() : username("") {}

TransactionHistory::TransactionHistory(const std::string& username) : username(username) {
    load();
}

std::string TransactionHistory::getTransactionsFilePath(const std::string& username) {
    return Utils::getDataDirectory() + "/transactions_" + username + ".dat";
}

void TransactionHistory::addBuyTransaction(const std::string& symbol, double quantity, double price) {
    Transaction t;
    t.id = nextId++;
    t.username = username;
    t.type = TransactionType::BUY;
    t.symbol = symbol;
    t.quantity = quantity;
    t.price = price;
    t.total = quantity * price;
    t.timestamp = std::time(nullptr);
    transactions.push_back(t);
    save();
}

void TransactionHistory::addSellTransaction(const std::string& symbol, double quantity, double price) {
    Transaction t;
    t.id = nextId++;
    t.username = username;
    t.type = TransactionType::SELL;
    t.symbol = symbol;
    t.quantity = quantity;
    t.price = price;
    t.total = quantity * price;
    t.timestamp = std::time(nullptr);
    transactions.push_back(t);
    save();
}

void TransactionHistory::addDepositTransaction(double amount) {
    Transaction t;
    t.id = nextId++;
    t.username = username;
    t.type = TransactionType::DEPOSIT;
    t.symbol = "USD";
    t.quantity = amount;
    t.price = 1.0;
    t.total = amount;
    t.timestamp = std::time(nullptr);
    transactions.push_back(t);
    save();
}

void TransactionHistory::addWithdrawalTransaction(double amount) {
    Transaction t;
    t.id = nextId++;
    t.username = username;
    t.type = TransactionType::WITHDRAWAL;
    t.symbol = "USD";
    t.quantity = amount;
    t.price = 1.0;
    t.total = amount;
    t.timestamp = std::time(nullptr);
    transactions.push_back(t);
    save();
}

std::vector<Transaction> TransactionHistory::getTransactionsBySymbol(const std::string& symbol) const {
    std::vector<Transaction> result;
    for (const auto& t : transactions) {
        if (t.symbol == symbol) result.push_back(t);
    }
    return result;
}

std::vector<Transaction> TransactionHistory::getRecentTransactions(int count) const {
    std::vector<Transaction> result;
    int start = std::max(0, (int)transactions.size() - count);
    for (int i = start; i < (int)transactions.size(); ++i) {
        result.push_back(transactions[i]);
    }
    return result;
}

bool TransactionHistory::save() const {
    Utils::ensureDirectoryExists(Utils::getDataDirectory());
    std::ofstream file(getTransactionsFilePath(username));
    if (!file.is_open()) return false;
    
    file << std::fixed << std::setprecision(8);
    for (const auto& t : transactions) {
        file << t.id << "|" << (int)t.type << "|" << t.symbol << "|"
             << t.quantity << "|" << t.price << "|" << t.total << "|"
             << t.timestamp << "\n";
    }
    file.close();
    return true;
}

bool TransactionHistory::load() {
    std::ifstream file(getTransactionsFilePath(username));
    if (!file.is_open()) return false;
    
    transactions.clear();
    std::string line;
    while (std::getline(file, line)) {
        std::vector<std::string> parts = Utils::split(line, '|');
        if (parts.size() >= 7) {
            Transaction t;
            t.id = std::stoi(parts[0]);
            t.username = username;
            t.type = static_cast<TransactionType>(std::stoi(parts[1]));
            t.symbol = parts[2];
            t.quantity = std::stod(parts[3]);
            t.price = std::stod(parts[4]);
            t.total = std::stod(parts[5]);
            t.timestamp = std::stoll(parts[6]);
            transactions.push_back(t);
            if (t.id >= nextId) nextId = t.id + 1;
        }
    }
    file.close();
    return true;
}

void TransactionHistory::displayAll() const {
    displayRecent((int)transactions.size());
}

void TransactionHistory::displayRecent(int count) const {
    std::cout << "\n========== TRANSACTION HISTORY ==========\n";

    auto recent = getRecentTransactions(count);
    if (recent.empty()) {
        std::cout << "No transactions yet.\n";
        std::cout << "=========================================\n";
        return;
    }

    std::cout << std::left << std::setw(6) << "ID"
              << std::setw(12) << "Type"
              << std::setw(12) << "Symbol"
              << std::right << std::setw(15) << "Quantity"
              << std::setw(15) << "Price"
              << std::setw(15) << "Total"
              << "  Date/Time\n";
    std::cout << std::string(95, '-') << "\n";

    for (const auto& t : recent) {
        std::cout << std::left << std::setw(6) << t.id
                  << std::setw(12) << t.getTypeString()
                  << std::setw(12) << t.symbol
                  << std::right << std::setw(15) << Utils::formatQuantity(t.quantity)
                  << std::setw(15) << Utils::formatCurrency(t.price)
                  << std::setw(15) << Utils::formatCurrency(t.total)
                  << "  " << t.getFormattedTime() << "\n";
    }

    std::cout << "=========================================\n";
}
