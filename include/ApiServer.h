#ifndef API_SERVER_H
#define API_SERVER_H

#include "httplib.h"
#include "json.h"
#include "User.h"
#include "Portfolio.h"
#include "Market.h"
#include "Transaction.h"
#include "TradingEngine.h"
#include <memory>
#include <map>

class ApiServer {
private:
    httplib::Server server;
    Market market;
    std::map<std::string, std::unique_ptr<Portfolio>> portfolios;
    std::map<std::string, std::unique_ptr<TransactionHistory>> histories;
    std::string currentUser;
    
    Portfolio* getPortfolio() {
        if (currentUser.empty()) return nullptr;
        if (portfolios.find(currentUser) == portfolios.end()) {
            portfolios[currentUser] = std::make_unique<Portfolio>(currentUser);
        }
        return portfolios[currentUser].get();
    }
    
    TransactionHistory* getHistory() {
        if (currentUser.empty()) return nullptr;
        if (histories.find(currentUser) == histories.end()) {
            histories[currentUser] = std::make_unique<TransactionHistory>(currentUser);
        }
        return histories[currentUser].get();
    }

public:
    ApiServer() {
        setupRoutes();
    }
    
    void setupRoutes();
    void run(int port = 8080);
    
    // API Handlers
    void handleLogin(const httplib::Request& req, httplib::Response& res);
    void handleRegister(const httplib::Request& req, httplib::Response& res);
    void handleLogout(const httplib::Request& req, httplib::Response& res);
    void handleGetUser(const httplib::Request& req, httplib::Response& res);
    void handleGetMarket(const httplib::Request& req, httplib::Response& res);
    void handleRefreshPrices(const httplib::Request& req, httplib::Response& res);
    void handleGetPortfolio(const httplib::Request& req, httplib::Response& res);
    void handleBuy(const httplib::Request& req, httplib::Response& res);
    void handleSell(const httplib::Request& req, httplib::Response& res);
    void handleDeposit(const httplib::Request& req, httplib::Response& res);
    void handleWithdraw(const httplib::Request& req, httplib::Response& res);
    void handleGetTransactions(const httplib::Request& req, httplib::Response& res);
};

#endif // API_SERVER_H

