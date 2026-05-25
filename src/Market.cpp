#include "Market.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <cmath>

#ifdef _WIN32
#include <windows.h>
#include <winhttp.h>
#pragma comment(lib, "winhttp.lib")
#else
#include <curl/curl.h>
#endif

Market::Market() : rng(std::chrono::steady_clock::now().time_since_epoch().count()) {
    initializeSimulatedStocks();
    fetchCryptoPrices();
}

void Market::initializeSimulatedStocks() {
    // Simulated stock prices with realistic 24h changes
    std::uniform_real_distribution<double> dist(-3.0, 3.0);

    assets["AAPL"] = {"AAPL", "Apple Inc.", 178.50, dist(rng), false};
    assets["GOOGL"] = {"GOOGL", "Alphabet Inc.", 141.25, dist(rng), false};
    assets["MSFT"] = {"MSFT", "Microsoft Corp.", 378.90, dist(rng), false};
    assets["AMZN"] = {"AMZN", "Amazon.com Inc.", 178.25, dist(rng), false};
    assets["TSLA"] = {"TSLA", "Tesla Inc.", 248.50, dist(rng), false};
    assets["META"] = {"META", "Meta Platforms", 505.75, dist(rng), false};
    assets["NVDA"] = {"NVDA", "NVIDIA Corp.", 875.30, dist(rng), false};
    assets["JPM"] = {"JPM", "JPMorgan Chase", 195.40, dist(rng), false};
    assets["V"] = {"V", "Visa Inc.", 275.80, dist(rng), false};
    assets["JNJ"] = {"JNJ", "Johnson & Johnson", 156.20, dist(rng), false};
}

void Market::updateSimulatedPrices() {
    std::uniform_real_distribution<double> dist(-2.0, 2.0);
    
    for (auto& [symbol, asset] : assets) {
        if (!asset.isCrypto) {
            double changePercent = dist(rng);
            asset.change24h = changePercent;
            asset.price *= (1.0 + changePercent / 100.0);
            asset.price = std::max(0.01, asset.price);
        }
    }
}

#ifdef _WIN32
std::string Market::httpGet(const std::string& url) {
    std::string result;

    // Extract path from URL (e.g., "https://api.binance.com/api/v3/ticker/24hr?symbol=BTCUSDT")
    std::string path = "/api/v3/ticker/price";  // default
    size_t pathStart = url.find("api.binance.com");
    if (pathStart != std::string::npos) {
        pathStart = url.find("/", pathStart);
        if (pathStart != std::string::npos) {
            path = url.substr(pathStart);
        }
    }

    // Convert path to wide string
    std::wstring wpath(path.begin(), path.end());

    HINTERNET hSession = WinHttpOpen(L"StockMarketApp/1.0",
                                      WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                      WINHTTP_NO_PROXY_NAME,
                                      WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return result;

    HINTERNET hConnect = WinHttpConnect(hSession, L"api.binance.com",
                                         INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        return result;
    }

    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", wpath.c_str(),
                                             NULL, WINHTTP_NO_REFERER,
                                             WINHTTP_DEFAULT_ACCEPT_TYPES,
                                             WINHTTP_FLAG_SECURE);
    if (!hRequest) {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return result;
    }

    if (WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                           WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
        WinHttpReceiveResponse(hRequest, NULL)) {
        DWORD dwSize = 0;
        do {
            dwSize = 0;
            WinHttpQueryDataAvailable(hRequest, &dwSize);
            if (dwSize > 0) {
                char* buffer = new char[dwSize + 1];
                DWORD dwDownloaded = 0;
                WinHttpReadData(hRequest, buffer, dwSize, &dwDownloaded);
                buffer[dwDownloaded] = '\0';
                result += buffer;
                delete[] buffer;
            }
        } while (dwSize > 0);
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);
    return result;
}
#else
size_t Market::WriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp) {
    userp->append((char*)contents, size * nmemb);
    return size * nmemb;
}

std::string Market::httpGet(const std::string& url) {
    std::string result;
    CURL* curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &result);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }
    return result;
}
#endif

bool Market::fetchCryptoPrices() {
    std::vector<std::string> cryptoSymbols = {"BTCUSDT", "ETHUSDT", "BNBUSDT", "SOLUSDT",
                                               "XRPUSDT", "DOGEUSDT", "ADAUSDT", "DOTUSDT"};
    std::map<std::string, std::string> cryptoNames = {
        {"BTCUSDT", "Bitcoin"}, {"ETHUSDT", "Ethereum"}, {"BNBUSDT", "BNB"},
        {"SOLUSDT", "Solana"}, {"XRPUSDT", "Ripple"}, {"DOGEUSDT", "Dogecoin"},
        {"ADAUSDT", "Cardano"}, {"DOTUSDT", "Polkadot"}
    };

    bool success = false;

    // Fetch each crypto with 24h change data
    for (const auto& symbol : cryptoSymbols) {
        std::string url = "https://api.binance.com/api/v3/ticker/24hr?symbol=" + symbol;
        std::string response = httpGet(url);

        if (!response.empty()) {
            // Parse lastPrice
            double price = 0.0;
            double change = 0.0;

            size_t pricePos = response.find("\"lastPrice\":\"");
            if (pricePos != std::string::npos) {
                pricePos += 13;
                size_t endPos = response.find("\"", pricePos);
                price = std::stod(response.substr(pricePos, endPos - pricePos));
            }

            // Parse priceChangePercent
            size_t changePos = response.find("\"priceChangePercent\":\"");
            if (changePos != std::string::npos) {
                changePos += 22;
                size_t endPos = response.find("\"", changePos);
                change = std::stod(response.substr(changePos, endPos - changePos));
            }

            if (price > 0) {
                assets[symbol] = {symbol, cryptoNames[symbol], price, change, true};
                success = true;
            }
        }
    }

    if (!success) {
        // Use fallback prices if API fails
        assets["BTCUSDT"] = {"BTCUSDT", "Bitcoin", 67500.0, 2.5, true};
        assets["ETHUSDT"] = {"ETHUSDT", "Ethereum", 3450.0, 1.8, true};
        assets["BNBUSDT"] = {"BNBUSDT", "BNB", 580.0, -0.5, true};
        assets["SOLUSDT"] = {"SOLUSDT", "Solana", 185.0, 3.2, true};
        assets["XRPUSDT"] = {"XRPUSDT", "Ripple", 0.62, -1.2, true};
        assets["DOGEUSDT"] = {"DOGEUSDT", "Dogecoin", 0.15, 0.8, true};
        assets["ADAUSDT"] = {"ADAUSDT", "Cardano", 0.45, 1.5, true};
        assets["DOTUSDT"] = {"DOTUSDT", "Polkadot", 7.25, -0.3, true};
    }

    return success;
}

void Market::simulateStockPrices() {
    updateSimulatedPrices();
}

void Market::refreshAllPrices() {
    fetchCryptoPrices();
    updateSimulatedPrices();
}

double Market::getPrice(const std::string& symbol) const {
    auto it = assets.find(symbol);
    return (it != assets.end()) ? it->second.price : 0.0;
}

Asset* Market::getAsset(const std::string& symbol) {
    auto it = assets.find(symbol);
    return (it != assets.end()) ? &it->second : nullptr;
}

std::map<std::string, double> Market::getAllPrices() const {
    std::map<std::string, double> prices;
    for (const auto& [symbol, asset] : assets) {
        prices[symbol] = asset.price;
    }
    return prices;
}

void Market::displayMarket() const {
    std::cout << "\n==================== MARKET OVERVIEW ====================\n\n";
    displayCryptos();
    std::cout << "\n";
    displayStocks();
    std::cout << "==========================================================\n";
}

void Market::displayCryptos() const {
    std::cout << "--- CRYPTOCURRENCIES (Live from Binance) ---\n";
    std::cout << std::left << std::setw(12) << "Symbol"
              << std::setw(15) << "Name"
              << std::right << std::setw(18) << "Price (USD)"
              << std::setw(12) << "24h %\n";
    std::cout << std::string(57, '-') << "\n";

    for (const auto& [symbol, asset] : assets) {
        if (asset.isCrypto) {
            std::cout << std::left << std::setw(12) << symbol
                      << std::setw(15) << asset.name
                      << std::right << std::setw(18) << Utils::formatCurrency(asset.price)
                      << std::setw(12) << Utils::formatPercent(asset.change24h) << "\n";
        }
    }
}

void Market::displayStocks() const {
    std::cout << "--- STOCKS (Simulated) ---\n";
    std::cout << std::left << std::setw(12) << "Symbol"
              << std::setw(20) << "Name"
              << std::right << std::setw(15) << "Price (USD)"
              << std::setw(10) << "Chg %\n";
    std::cout << std::string(57, '-') << "\n";

    for (const auto& [symbol, asset] : assets) {
        if (!asset.isCrypto) {
            std::cout << std::left << std::setw(12) << symbol
                      << std::setw(20) << asset.name
                      << std::right << std::setw(15) << Utils::formatCurrency(asset.price)
                      << std::setw(10) << Utils::formatPercent(asset.change24h) << "\n";
        }
    }
}

std::vector<std::string> Market::getCryptoSymbols() const {
    std::vector<std::string> symbols;
    for (const auto& [symbol, asset] : assets) {
        if (asset.isCrypto) symbols.push_back(symbol);
    }
    return symbols;
}

std::vector<std::string> Market::getStockSymbols() const {
    std::vector<std::string> symbols;
    for (const auto& [symbol, asset] : assets) {
        if (!asset.isCrypto) symbols.push_back(symbol);
    }
    return symbols;
}

