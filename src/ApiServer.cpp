#include "ApiServer.h"
#include "Utils.h"
#include <iostream>

void ApiServer::setupRoutes() {
    server.set_base_dir("web");
    
    // Auth routes
    server.Post("/api/login", [this](const httplib::Request& req, httplib::Response& res) {
        handleLogin(req, res);
    });
    
    server.Post("/api/register", [this](const httplib::Request& req, httplib::Response& res) {
        handleRegister(req, res);
    });
    
    server.Post("/api/logout", [this](const httplib::Request& req, httplib::Response& res) {
        handleLogout(req, res);
    });
    
    server.Get("/api/user", [this](const httplib::Request& req, httplib::Response& res) {
        handleGetUser(req, res);
    });
    
    // Market routes
    server.Get("/api/market", [this](const httplib::Request& req, httplib::Response& res) {
        handleGetMarket(req, res);
    });
    
    server.Post("/api/market/refresh", [this](const httplib::Request& req, httplib::Response& res) {
        handleRefreshPrices(req, res);
    });
    
    // Portfolio routes
    server.Get("/api/portfolio", [this](const httplib::Request& req, httplib::Response& res) {
        handleGetPortfolio(req, res);
    });
    
    // Trading routes
    server.Post("/api/trade/buy", [this](const httplib::Request& req, httplib::Response& res) {
        handleBuy(req, res);
    });
    
    server.Post("/api/trade/sell", [this](const httplib::Request& req, httplib::Response& res) {
        handleSell(req, res);
    });
    
    server.Post("/api/deposit", [this](const httplib::Request& req, httplib::Response& res) {
        handleDeposit(req, res);
    });
    
    server.Post("/api/withdraw", [this](const httplib::Request& req, httplib::Response& res) {
        handleWithdraw(req, res);
    });
    
    // Transaction routes
    server.Get("/api/transactions", [this](const httplib::Request& req, httplib::Response& res) {
        handleGetTransactions(req, res);
    });
}

void ApiServer::run(int port) {
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "   STOCK MARKET TRADING PLATFORM\n";
    std::cout << "========================================\n";
    std::cout << "Open your browser at: http://localhost:" << port << "\n";
    std::cout << "Press Ctrl+C to stop the server\n";
    std::cout << "========================================\n\n";
    
    server.listen("0.0.0.0", port);
}

void ApiServer::handleLogin(const httplib::Request& req, httplib::Response& res) {
    auto data = json::parse(req.body);
    std::string username = data["username"];
    std::string password = data["password"];
    
    User* user = User::login(username, password);
    if (user) {
        currentUser = username;
        delete user;
        
        json::Object response;
        response.add("success", true)
                .add("message", "Login successful")
                .add("username", username);
        res.set_content(response.str(), "application/json");
    } else {
        json::Object response;
        response.add("success", false)
                .add("message", "Invalid username or password");
        res.status = 401;
        res.set_content(response.str(), "application/json");
    }
}

void ApiServer::handleRegister(const httplib::Request& req, httplib::Response& res) {
    auto data = json::parse(req.body);
    std::string username = data["username"];
    std::string password = data["password"];

    if (username.empty() || password.length() < 4) {
        json::Object response;
        response.add("success", false)
                .add("message", "Username required, password min 4 chars");
        res.status = 400;
        res.set_content(response.str(), "application/json");
        return;
    }
    
    if (User::registerUser(username, password)) {
        currentUser = username;
        json::Object response;
        response.add("success", true)
                .add("message", "Registration successful")
                .add("username", username);
        res.set_content(response.str(), "application/json");
    } else {
        json::Object response;
        response.add("success", false)
                .add("message", "Username already exists");
        res.status = 400;
        res.set_content(response.str(), "application/json");
    }
}

void ApiServer::handleLogout(const httplib::Request& req, httplib::Response& res) {
    currentUser = "";
    portfolios.clear();
    histories.clear();
    
    json::Object response;
    response.add("success", true).add("message", "Logged out");
    res.set_content(response.str(), "application/json");
}

void ApiServer::handleGetUser(const httplib::Request& req, httplib::Response& res) {
    if (currentUser.empty()) {
        json::Object response;
        response.add("loggedIn", false);
        res.set_content(response.str(), "application/json");
    } else {
        Portfolio* p = getPortfolio();
        json::Object response;
        response.add("loggedIn", true)
                .add("username", currentUser)
                .add("balance", p ? p->getCashBalance() : 0.0);
        res.set_content(response.str(), "application/json");
    }
}

void ApiServer::handleGetMarket(const httplib::Request& req, httplib::Response& res) {
    json::Array cryptos, stocks;

    for (const auto& [symbol, asset] : market.getAllAssets()) {
        json::Object obj;
        obj.add("symbol", symbol)
           .add("name", asset.name)
           .add("price", asset.price)
           .add("change", asset.change24h)
           .add("isCrypto", asset.isCrypto);

        if (asset.isCrypto) {
            cryptos.add(obj);
        } else {
            stocks.add(obj);
        }
    }

    json::Object response;
    response.addRaw("cryptos", cryptos.str())
            .addRaw("stocks", stocks.str());
    res.set_content(response.str(), "application/json");
}

void ApiServer::handleRefreshPrices(const httplib::Request& req, httplib::Response& res) {
    market.refreshAllPrices();
    handleGetMarket(req, res);
}

void ApiServer::handleGetPortfolio(const httplib::Request& req, httplib::Response& res) {
    if (currentUser.empty()) {
        res.status = 401;
        json::Object response;
        response.add("error", "Not logged in");
        res.set_content(response.str(), "application/json");
        return;
    }

    Portfolio* p = getPortfolio();
    auto prices = market.getAllPrices();

    json::Array holdings;
    double totalValue = p->getCashBalance();

    for (const auto& [symbol, h] : p->getAllHoldings()) {
        double currentPrice = prices.count(symbol) ? prices.at(symbol) : h.avgBuyPrice;
        double value = h.quantity * currentPrice;
        double pl = ((currentPrice - h.avgBuyPrice) / h.avgBuyPrice) * 100;
        totalValue += value;

        json::Object obj;
        obj.add("symbol", symbol)
           .add("quantity", h.quantity)
           .add("avgPrice", h.avgBuyPrice)
           .add("currentPrice", currentPrice)
           .add("value", value)
           .add("profitLoss", pl);
        holdings.add(obj);
    }

    json::Object response;
    response.add("cashBalance", p->getCashBalance())
            .add("totalValue", totalValue)
            .addRaw("holdings", holdings.str());
    res.set_content(response.str(), "application/json");
}

void ApiServer::handleBuy(const httplib::Request& req, httplib::Response& res) {
    if (currentUser.empty()) {
        res.status = 401;
        json::Object response;
        response.add("success", false).add("message", "Not logged in");
        res.set_content(response.str(), "application/json");
        return;
    }

    auto data = json::parse(req.body);
    std::string symbol = data["symbol"];
    double quantity = std::stod(data["quantity"]);

    Portfolio* p = getPortfolio();
    TransactionHistory* h = getHistory();
    TradingEngine engine(market, *p, *h);

    OrderResult result = engine.buyAsset(symbol, quantity);

    json::Object response;
    response.add("success", result.status == OrderStatus::SUCCESS)
            .add("message", result.message)
            .add("price", result.executedPrice)
            .add("total", result.totalCost);

    if (result.status != OrderStatus::SUCCESS) res.status = 400;
    res.set_content(response.str(), "application/json");
}

void ApiServer::handleSell(const httplib::Request& req, httplib::Response& res) {
    if (currentUser.empty()) {
        res.status = 401;
        json::Object response;
        response.add("success", false).add("message", "Not logged in");
        res.set_content(response.str(), "application/json");
        return;
    }

    auto data = json::parse(req.body);
    std::string symbol = data["symbol"];
    double quantity = std::stod(data["quantity"]);

    Portfolio* p = getPortfolio();
    TransactionHistory* h = getHistory();
    TradingEngine engine(market, *p, *h);

    OrderResult result = engine.sellAsset(symbol, quantity);

    json::Object response;
    response.add("success", result.status == OrderStatus::SUCCESS)
            .add("message", result.message)
            .add("price", result.executedPrice)
            .add("total", result.totalCost);

    if (result.status != OrderStatus::SUCCESS) res.status = 400;
    res.set_content(response.str(), "application/json");
}

void ApiServer::handleDeposit(const httplib::Request& req, httplib::Response& res) {
    if (currentUser.empty()) {
        res.status = 401;
        return;
    }

    auto data = json::parse(req.body);
    double amount = std::stod(data["amount"]);

    Portfolio* p = getPortfolio();
    TransactionHistory* h = getHistory();
    TradingEngine engine(market, *p, *h);

    OrderResult result = engine.deposit(amount);

    json::Object response;
    response.add("success", result.status == OrderStatus::SUCCESS)
            .add("message", result.message)
            .add("newBalance", p->getCashBalance());
    res.set_content(response.str(), "application/json");
}

void ApiServer::handleWithdraw(const httplib::Request& req, httplib::Response& res) {
    if (currentUser.empty()) {
        res.status = 401;
        return;
    }

    auto data = json::parse(req.body);
    double amount = std::stod(data["amount"]);

    Portfolio* p = getPortfolio();
    TransactionHistory* h = getHistory();
    TradingEngine engine(market, *p, *h);

    OrderResult result = engine.withdraw(amount);

    json::Object response;
    response.add("success", result.status == OrderStatus::SUCCESS)
            .add("message", result.message)
            .add("newBalance", p->getCashBalance());
    res.set_content(response.str(), "application/json");
}

void ApiServer::handleGetTransactions(const httplib::Request& req, httplib::Response& res) {
    if (currentUser.empty()) {
        res.status = 401;
        return;
    }

    TransactionHistory* h = getHistory();
    auto transactions = h->getRecentTransactions(50);

    json::Array arr;
    for (const auto& t : transactions) {
        json::Object obj;
        obj.add("id", t.id)
           .add("type", t.getTypeString())
           .add("symbol", t.symbol)
           .add("quantity", t.quantity)
           .add("price", t.price)
           .add("total", t.total)
           .add("time", t.getFormattedTime());
        arr.add(obj);
    }

    json::Object response;
    response.addRaw("transactions", arr.str());
    res.set_content(response.str(), "application/json");
}

