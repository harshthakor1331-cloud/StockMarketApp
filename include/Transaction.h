#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <vector>
#include <ctime>
#include <fstream>

enum class TransactionType {
    BUY,
    SELL,
    DEPOSIT,
    WITHDRAWAL
};

struct Transaction {
    int id;
    std::string username;
    TransactionType type;
    std::string symbol;
    double quantity;
    double price;
    double total;
    std::time_t timestamp;
    
    std::string getTypeString() const;
    std::string getFormattedTime() const;
};

class TransactionHistory {
private:
    std::string username;
    std::vector<Transaction> transactions;
    static int nextId;
    
    static std::string getTransactionsFilePath(const std::string& username);

public:
    TransactionHistory();
    TransactionHistory(const std::string& username);
    
    // Add transactions
    void addBuyTransaction(const std::string& symbol, double quantity, double price);
    void addSellTransaction(const std::string& symbol, double quantity, double price);
    void addDepositTransaction(double amount);
    void addWithdrawalTransaction(double amount);
    
    // Getters
    const std::vector<Transaction>& getAllTransactions() const { return transactions; }
    std::vector<Transaction> getTransactionsBySymbol(const std::string& symbol) const;
    std::vector<Transaction> getRecentTransactions(int count) const;
    
    // Persistence
    bool save() const;
    bool load();
    
    // Display
    void displayAll() const;
    void displayRecent(int count = 10) const;
};

#endif // TRANSACTION_H

