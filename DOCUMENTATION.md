# TradePro - Professional Trading Platform
## Complete Documentation & Setup Guide
### Version 2.0.0

---

# PART 1: QUICK START GUIDE

## System Requirements

| Component | Windows | Linux | macOS |
|-----------|---------|-------|-------|
| Compiler | Visual Studio 2019+ or MinGW-w64 | GCC 8+ | Xcode CLI |
| CMake | 3.14 or higher | 3.14 or higher | 3.14 or higher |
| Additional | - | libcurl-dev | - (built-in) |

## Installation Steps

### Step 1: Extract/Clone the Project
Place the `StockMarketApp` folder in your desired location.

### Step 2: Build the Application

**Windows (PowerShell/CMD):**
```
cd StockMarketApp
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

**Linux/macOS (Terminal):**
```
cd StockMarketApp
mkdir build && cd build
cmake ..
make
```

### Step 3: Run the Application
```
cd build
TradePro.exe        # Windows
./TradePro          # Linux/macOS
```

### Step 4: Access the Web Interface
Open your browser and go to: **http://localhost:8080**

---

# PART 2: PROJECT OVERVIEW

## What is TradePro?

TradePro is a full-stack trading simulation platform that allows users to:
- Trade cryptocurrencies with **REAL live prices** from CoinGecko API
- Trade stocks with **simulated realistic prices**
- Manage a virtual portfolio with $10,000 starting balance
- Track profit/loss and view transaction history
- Visualize data with interactive charts

## Technology Stack

| Layer | Technology |
|-------|------------|
| Backend | C++17 with cpp-httplib (HTTP server) |
| Frontend | HTML5, CSS3, JavaScript (ES6+) |
| Charts | Chart.js |
| Data Storage | JSON files (no database required) |
| Crypto Prices | CoinGecko API (free, no key needed) |

---

# PART 3: FILE STRUCTURE

```
StockMarketApp/
├── CMakeLists.txt        # Build configuration
├── README.md             # Quick reference
├── DOCUMENTATION.md      # This file
│
├── include/              # C++ Header Files
│   ├── ApiServer.h       # HTTP API endpoints
│   ├── Market.h          # Price management
│   ├── Portfolio.h       # User holdings
│   ├── TradingEngine.h   # Trade execution
│   ├── Transaction.h     # Trade records
│   ├── User.h            # Authentication
│   ├── Utils.h           # Helper functions
│   ├── httplib.h         # HTTP library
│   └── json.h            # JSON library
│
├── src/                  # C++ Source Files
│   ├── main_web.cpp      # Web server entry
│   ├── main.cpp          # Console entry
│   ├── ApiServer.cpp     # API implementation
│   ├── Market.cpp        # Market logic
│   ├── Portfolio.cpp     # Portfolio logic
│   ├── TradingEngine.cpp # Trading logic
│   ├── Transaction.cpp   # Transaction logic
│   ├── User.cpp          # User logic
│   └── Utils.cpp         # Utilities
│
├── web/                  # Frontend Files
│   ├── index.html        # Main page
│   ├── styles.css        # Styling
│   └── app.js            # Application logic
│
└── build/                # Output (after build)
    ├── TradePro.exe      # Web server
    ├── TradePro_Console  # Console version
    ├── data/             # User data
    └── web/              # Web files copy
```

---

# PART 4: DETAILED BUILD INSTRUCTIONS

## Windows with Visual Studio

1. **Install Prerequisites:**
   - Download CMake from https://cmake.org/download/
   - Install Visual Studio 2019+ with "Desktop development with C++"

2. **Open Developer Command Prompt** (or PowerShell)

3. **Navigate and Build:**
   ```
   cd path\to\StockMarketApp
   mkdir build
   cd build
   cmake ..
   cmake --build . --config Release
   ```

4. **Verify Output:**
   - Check for `TradePro.exe` in the build folder
   - Check for `web/` folder with HTML, CSS, JS files

## Windows with MinGW

1. **Install MinGW-w64** from https://www.mingw-w64.org/

2. **Build:**
   ```
   cd path\to\StockMarketApp
   mkdir build
   cd build
   cmake -G "MinGW Makefiles" ..
   mingw32-make
   ```

## Linux (Ubuntu/Debian)

1. **Install Dependencies:**
   ```
   sudo apt update
   sudo apt install cmake g++ libcurl4-openssl-dev
   ```

2. **Build:**
   ```
   cd StockMarketApp
   mkdir build && cd build
   cmake ..
   make -j$(nproc)
   ```

## macOS

1. **Install Xcode Command Line Tools:**
   ```
   xcode-select --install
   ```

2. **Install CMake (if needed):**
   ```
   brew install cmake
   ```

3. **Build:**
   ```
   cd StockMarketApp
   mkdir build && cd build
   cmake ..
   make
   ```

---

# PART 5: RUNNING THE APPLICATION

## Starting the Web Server

1. Navigate to build folder:
   ```
   cd build
   ```

2. Run the executable:
   ```
   TradePro.exe    # Windows
   ./TradePro      # Linux/macOS
   ```

3. You should see:
   ```
   ╔════════════════════════════════════════════════════════════════╗
   ║        TradePro - Professional Trading Platform                ║
   ║                    Version 2.0.0                               ║
   ╠════════════════════════════════════════════════════════════════╣
   ║  Server running at: http://localhost:8080                      ║
   ║  Press Ctrl+C to stop                                          ║
   ╚════════════════════════════════════════════════════════════════╝
   ```

4. Open browser to: **http://localhost:8080**

## Stopping the Server

Press `Ctrl+C` in the terminal/command prompt.

---

# PART 6: USER GUIDE

## Registration & Login

1. **First Time Users:**
   - Click "Register" tab
   - Enter a username (any)
   - Enter a password (any)
   - Click "Register"
   - You receive **$10,000** virtual money!

2. **Returning Users:**
   - Enter your credentials
   - Click "Login"

## Trading Workflow

### Buying Assets

1. Go to **Dashboard** or **Market** tab
2. Find the asset you want (BTC, ETH, AAPL, etc.)
3. Click the **Buy** button
4. Enter the quantity
5. Review the total cost
6. Click **Confirm Buy**

### Selling Assets

1. Go to **Portfolio** tab
2. Find your holding
3. Click the **Sell** button
4. Enter quantity to sell
5. Click **Confirm Sell**

### Managing Funds

1. Go to **Portfolio** tab
2. Click **Deposit** to add virtual money
3. Click **Withdraw** to remove funds

## Understanding the Interface

### Dashboard Tab
- **Balance Card**: Your available cash
- **Portfolio Value**: Total value of holdings
- **24h Change**: Today's gain/loss
- **Holdings Chart**: Pie chart of allocations
- **Quick Trade**: Fast trading panel

### Market Tab
- **Cryptocurrency Table**: Live prices from CoinGecko
- **Stock Table**: Simulated stock prices
- **Price Chart**: Click any asset to see history
- **Buy/Sell Buttons**: Quick trade access

### Portfolio Tab
- **Summary Stats**: Cash, Holdings, Total Value
- **Holdings Table**: All your positions with P/L
- **Deposit/Withdraw**: Fund management

### History Tab
- **Transaction Log**: All trades, deposits, withdrawals
- **Timestamps**: When each action occurred

---

# PART 7: API DOCUMENTATION

## Base URL
```
http://localhost:8080/api
```

## Endpoints

### POST /api/register
Register a new user.
```json
Request:  {"username": "john", "password": "secret123"}
Response: {"success": true, "message": "User registered successfully"}
```

### POST /api/login
Login existing user.
```json
Request:  {"username": "john", "password": "secret123"}
Response: {"success": true, "token": "abc123..."}
```

### GET /api/market
Get all market data (requires auth header).
```json
Response: {
  "cryptos": [{"symbol": "BTC", "price": 97000.50, "change": 2.5}, ...],
  "stocks": [{"symbol": "AAPL", "price": 234.50, "change": -0.3}, ...]
}
```

### POST /api/trade
Execute a trade.
```json
Request:  {"symbol": "BTC", "quantity": 0.1, "action": "buy"}
Response: {"success": true, "message": "Bought 0.1 BTC at $97,000"}
```

### GET /api/portfolio
Get user's portfolio.
```json
Response: {
  "cashBalance": 5000.00,
  "totalValue": 15000.00,
  "holdings": [{"symbol": "BTC", "quantity": 0.1, "value": 9700}, ...]
}
```

### GET /api/transactions
Get transaction history.
```json
Response: [
  {"id": 1, "type": "BUY", "symbol": "BTC", "quantity": 0.1, "price": 97000, ...},
  ...
]
```

---

# PART 8: TROUBLESHOOTING

## Common Issues

| Issue | Cause | Solution |
|-------|-------|----------|
| "Port 8080 already in use" | Another app using port | Kill the process or change port |
| "Cannot connect to server" | Firewall blocking | Allow through firewall |
| "Crypto prices not loading" | No internet | Check connection |
| "CMake not found" | Not installed/not in PATH | Install CMake, add to PATH |
| "web folder not found" | Build issue | Ensure web/ copied to build/ |

## Resetting Data

To reset all user accounts and start fresh:
```
cd build
rm -rf data/*     # Linux/macOS
del /s data\*     # Windows
```

## Debug Logs

Check `build/debug.log` for server logs.

---

# PART 9: FOR DEVELOPERS

## Key Classes

| Class | File | Purpose |
|-------|------|---------|
| `ApiServer` | ApiServer.cpp | HTTP routing |
| `TradingEngine` | TradingEngine.cpp | Order execution |
| `Market` | Market.cpp | Price fetching |
| `Portfolio` | Portfolio.cpp | Holdings management |
| `User` | User.cpp | Authentication |

## Adding New Assets

1. Edit `src/Market.cpp`
2. Add symbol to appropriate list
3. Rebuild the project

## Changing Port

1. Edit `src/main_web.cpp`
2. Find `const int PORT = 8080;`
3. Change to desired port
4. Rebuild

---

# APPENDIX: SUPPORTED ASSETS

## Cryptocurrencies (Live Prices)

| Symbol | Name |
|--------|------|
| BTC | Bitcoin |
| ETH | Ethereum |
| BNB | Binance Coin |
| SOL | Solana |
| ADA | Cardano |
| XRP | Ripple |
| DOGE | Dogecoin |
| MATIC | Polygon |

## Stocks (Simulated)

| Symbol | Company |
|--------|---------|
| AAPL | Apple Inc. |
| GOOGL | Alphabet Inc. |
| MSFT | Microsoft Corp. |
| AMZN | Amazon.com Inc. |
| META | Meta Platforms |
| NVDA | NVIDIA Corp. |
| TSLA | Tesla Inc. |

---

**Document Version:** 2.0.0
**Last Updated:** December 2024
**Platform:** TradePro Trading Simulator

