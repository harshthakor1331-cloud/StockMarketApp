#include "User.h"
#include "Portfolio.h"
#include "Market.h"
#include "Transaction.h"
#include "TradingEngine.h"
#include "Utils.h"
#include <iostream>
#include <memory>

class StockMarketApp {
private:
    std::unique_ptr<User> currentUser;
    std::unique_ptr<Portfolio> portfolio;
    std::unique_ptr<TransactionHistory> transactionHistory;
    Market market;
    std::unique_ptr<TradingEngine> tradingEngine;
    bool running;

    void displayBanner() {
        Utils::clearScreen();
        std::cout << R"(
  ╔═══════════════════════════════════════════════════════════════╗
  ║     ███████╗████████╗ ██████╗  ██████╗██╗  ██╗                ║
  ║     ██╔════╝╚══██╔══╝██╔═══██╗██╔════╝██║ ██╔╝                ║
  ║     ███████╗   ██║   ██║   ██║██║     █████╔╝                 ║
  ║     ╚════██║   ██║   ██║   ██║██║     ██╔═██╗                 ║
  ║     ███████║   ██║   ╚██████╔╝╚██████╗██║  ██╗                ║
  ║     ╚══════╝   ╚═╝    ╚═════╝  ╚═════╝╚═╝  ╚═╝                ║
  ║                 MARKET TRADING PLATFORM                       ║
  ║          Real Crypto Prices from Binance API                  ║
  ╚═══════════════════════════════════════════════════════════════╝
)" << std::endl;
    }

    void displayLoginMenu() {
        std::cout << "\n=== Welcome to Stock Market App ===\n";
        std::cout << "1. Login\n";
        std::cout << "2. Register\n";
        std::cout << "3. Exit\n";
        std::cout << "===================================\n";
    }

    void displayMainMenu() {
        std::cout << "\n============ MAIN MENU ============\n";
        std::cout << "User: " << currentUser->getUsername() << "\n";
        std::cout << "Balance: " << Utils::formatCurrency(portfolio->getCashBalance()) << "\n";
        std::cout << "-----------------------------------\n";
        std::cout << "1. View Market Prices\n";
        std::cout << "2. View Portfolio\n";
        std::cout << "3. Buy Asset\n";
        std::cout << "4. Sell Asset\n";
        std::cout << "5. Transaction History\n";
        std::cout << "6. Deposit Funds\n";
        std::cout << "7. Withdraw Funds\n";
        std::cout << "8. Refresh Prices\n";
        std::cout << "9. Logout\n";
        std::cout << "0. Exit\n";
        std::cout << "===================================\n";
    }

    bool handleLogin() {
        std::string username = Utils::getInput("Username: ");
        std::string password = Utils::getInput("Password: ");
        
        currentUser.reset(User::login(username, password));
        if (currentUser) {
            std::cout << "\nLogin successful! Welcome back, " << username << "!\n";
            initializeUserSession();
            return true;
        }
        std::cout << "\nInvalid username or password.\n";
        return false;
    }

    bool handleRegistration() {
        std::string username = Utils::getInput("Choose username: ");
        std::string password = Utils::getInput("Choose password (min 4 chars): ");
        std::string confirm = Utils::getInput("Confirm password: ");
        
        if (password != confirm) {
            std::cout << "Passwords do not match.\n";
            return false;
        }
        
        if (User::registerUser(username, password)) {
            currentUser.reset(User::login(username, password));
            if (currentUser) {
                initializeUserSession();
                return true;
            }
        }
        return false;
    }

    void initializeUserSession() {
        portfolio = std::make_unique<Portfolio>(currentUser->getUsername());
        transactionHistory = std::make_unique<TransactionHistory>(currentUser->getUsername());
        tradingEngine = std::make_unique<TradingEngine>(market, *portfolio, *transactionHistory);
    }

    void handleViewMarket() {
        market.displayMarket();
        Utils::pauseScreen();
    }

    void handleViewPortfolio() {
        portfolio->display(market.getAllPrices());
        Utils::pauseScreen();
    }

    void handleBuy() {
        std::cout << "\n=== BUY ASSET ===\n";
        market.displayMarket();
        
        std::string symbol = Utils::getInput("\nEnter symbol to buy: ");
        double quantity = Utils::getDoubleInput("Enter quantity: ");
        
        OrderResult result = tradingEngine->buyAsset(symbol, quantity);
        
        if (result.status == OrderStatus::SUCCESS) {
            Utils::setConsoleColor(COLOR_GREEN);
        } else {
            Utils::setConsoleColor(COLOR_RED);
        }
        std::cout << "\n" << result.message << "\n";
        Utils::resetConsoleColor();
        Utils::pauseScreen();
    }

    void handleSell() {
        std::cout << "\n=== SELL ASSET ===\n";
        portfolio->display(market.getAllPrices());
        
        std::string symbol = Utils::getInput("\nEnter symbol to sell: ");
        double quantity = Utils::getDoubleInput("Enter quantity: ");
        
        OrderResult result = tradingEngine->sellAsset(symbol, quantity);
        
        if (result.status == OrderStatus::SUCCESS) {
            Utils::setConsoleColor(COLOR_GREEN);
        } else {
            Utils::setConsoleColor(COLOR_RED);
        }
        std::cout << "\n" << result.message << "\n";
        Utils::resetConsoleColor();
        Utils::pauseScreen();
    }

    void handleTransactionHistory() {
        transactionHistory->displayRecent(20);
        Utils::pauseScreen();
    }

    void handleDeposit() {
        std::cout << "\n=== DEPOSIT FUNDS ===\n";
        std::cout << "Current Balance: " << Utils::formatCurrency(portfolio->getCashBalance()) << "\n";
        double amount = Utils::getDoubleInput("Enter amount to deposit: $");

        OrderResult result = tradingEngine->deposit(amount);

        if (result.status == OrderStatus::SUCCESS) {
            Utils::setConsoleColor(COLOR_GREEN);
            std::cout << "\n" << result.message << "\n";
            std::cout << "New Balance: " << Utils::formatCurrency(portfolio->getCashBalance()) << "\n";
        } else {
            Utils::setConsoleColor(COLOR_RED);
            std::cout << "\n" << result.message << "\n";
        }
        Utils::resetConsoleColor();
        Utils::pauseScreen();
    }

    void handleWithdraw() {
        std::cout << "\n=== WITHDRAW FUNDS ===\n";
        std::cout << "Current Balance: " << Utils::formatCurrency(portfolio->getCashBalance()) << "\n";
        double amount = Utils::getDoubleInput("Enter amount to withdraw: $");

        OrderResult result = tradingEngine->withdraw(amount);

        if (result.status == OrderStatus::SUCCESS) {
            Utils::setConsoleColor(COLOR_GREEN);
            std::cout << "\n" << result.message << "\n";
            std::cout << "New Balance: " << Utils::formatCurrency(portfolio->getCashBalance()) << "\n";
        } else {
            Utils::setConsoleColor(COLOR_RED);
            std::cout << "\n" << result.message << "\n";
        }
        Utils::resetConsoleColor();
        Utils::pauseScreen();
    }

    void handleRefreshPrices() {
        std::cout << "\nRefreshing market prices...\n";
        market.refreshAllPrices();
        Utils::setConsoleColor(COLOR_GREEN);
        std::cout << "Prices updated successfully!\n";
        Utils::resetConsoleColor();
        market.displayMarket();
        Utils::pauseScreen();
    }

    void handleLogout() {
        if (currentUser) {
            currentUser->logout();
            currentUser.reset();
            portfolio.reset();
            transactionHistory.reset();
            tradingEngine.reset();
        }
    }

public:
    StockMarketApp() : running(true) {}

    void run() {
        displayBanner();

        // Login/Register loop
        while (running && !currentUser) {
            displayLoginMenu();
            int choice = Utils::getIntInput("Select option: ");

            switch (choice) {
                case 1:
                    handleLogin();
                    break;
                case 2:
                    handleRegistration();
                    break;
                case 3:
                    running = false;
                    break;
                default:
                    std::cout << "Invalid option.\n";
            }
        }

        // Main application loop
        while (running && currentUser) {
            displayBanner();
            displayMainMenu();
            int choice = Utils::getIntInput("Select option: ");

            switch (choice) {
                case 1: handleViewMarket(); break;
                case 2: handleViewPortfolio(); break;
                case 3: handleBuy(); break;
                case 4: handleSell(); break;
                case 5: handleTransactionHistory(); break;
                case 6: handleDeposit(); break;
                case 7: handleWithdraw(); break;
                case 8: handleRefreshPrices(); break;
                case 9:
                    handleLogout();
                    displayBanner();
                    break;
                case 0:
                    running = false;
                    break;
                default:
                    std::cout << "Invalid option.\n";
            }
        }

        std::cout << "\nThank you for using Stock Market App! Goodbye!\n";
    }
};

int main() {
    try {
        StockMarketApp app;
        app.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}

