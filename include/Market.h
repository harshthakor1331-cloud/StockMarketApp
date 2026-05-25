#ifndef MARKET_H
#define MARKET_H

#include <string>
#include <map>
#include <vector>
#include <random>
#include <chrono>

struct Asset {
    std::string symbol;
    std::string name;
    double price;
    double change24h;
    bool isCrypto;
};

class Market {
private:
    std::map<std::string, Asset> assets;
    std::mt19937 rng;
    
    // Simulated stock prices
    void initializeSimulatedStocks();
    void updateSimulatedPrices();
    
    // HTTP helper for Binance API
    static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp);
    std::string httpGet(const std::string& url);
    
public:
    Market();
    
    // Price fetching
    bool fetchCryptoPrices();  // From Binance API
    void simulateStockPrices(); // For stocks
    void refreshAllPrices();
    
    // Getters
    double getPrice(const std::string& symbol) const;
    Asset* getAsset(const std::string& symbol);
    const std::map<std::string, Asset>& getAllAssets() const { return assets; }
    std::map<std::string, double> getAllPrices() const;
    
    // Display
    void displayMarket() const;
    void displayCryptos() const;
    void displayStocks() const;
    
    // Asset categories
    std::vector<std::string> getCryptoSymbols() const;
    std::vector<std::string> getStockSymbols() const;
};

#endif // MARKET_H

