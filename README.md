# TradePro - Professional Trading Platform

<p align="center">
  <img src="https://img.shields.io/badge/C++-17-blue.svg" alt="C++17">
  <img src="https://img.shields.io/badge/CMake-3.14+-green.svg" alt="CMake">
  <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg" alt="Platform">
  <img src="https://img.shields.io/badge/Version-2.0.0-orange.svg" alt="Version">
</p>

A full-featured stock and cryptocurrency trading simulation platform built with **C++17** backend and a modern responsive **web interface**.

---

## 📋 Table of Contents

- [Features](#-features)
- [Architecture](#-architecture)
- [Project Structure](#-project-structure)
- [Prerequisites](#-prerequisites)
- [Installation & Build](#-installation--build)
- [Running the Application](#-running-the-application)
- [API Reference](#-api-reference)
- [User Guide](#-user-guide)
- [Troubleshooting](#-troubleshooting)

---

## 🚀 Features

### Trading Features
| Feature | Description |
|---------|-------------|
| **Real-time Crypto Prices** | Live data from CoinGecko API (BTC, ETH, BNB, SOL, ADA, XRP, DOGE, MATIC) |
| **Simulated Stock Trading** | Trade popular stocks (AAPL, GOOGL, MSFT, AMZN, META, NVDA, TSLA) |
| **Portfolio Management** | Track holdings, profit/loss, and portfolio allocation |
| **Transaction History** | Complete record of all trades, deposits, and withdrawals |
| **Interactive Charts** | Price history charts with multiple time periods |

### User Features
| Feature | Description |
|---------|-------------|
| **User Authentication** | Secure login system with password hashing (SHA-256) |
| **Persistent Data** | All user data saved locally in JSON format |
| **Starting Bonus** | New users receive **$10,000** virtual money |
| **Multi-user Support** | Multiple users can register and trade independently |

### Technical Features
| Feature | Description |
|---------|-------------|
| **RESTful API** | C++ HTTP server using cpp-httplib |
| **Modern Web UI** | Responsive dark-themed interface with real-time updates |
| **Cross-platform** | Windows (WinHTTP), Linux/macOS (libcurl) |
| **No External DB** | File-based storage - no database setup required |

---

## 🏗️ Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                        Web Browser                               │
│                   (HTML/CSS/JavaScript)                          │
└─────────────────────────────┬───────────────────────────────────┘
                              │ HTTP Requests (Port 8080)
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│                     API Server (C++ Backend)                     │
│                      (cpp-httplib)                               │
├─────────────────────────────────────────────────────────────────┤
│  /api/register  │  /api/login  │  /api/market  │  /api/trade   │
│  /api/portfolio │  /api/transactions  │  /api/deposit  │ etc.  │
└─────────────────────────────┬───────────────────────────────────┘
                              │
        ┌─────────────────────┼─────────────────────┐
        ▼                     ▼                     ▼
┌───────────────┐   ┌─────────────────┐   ┌─────────────────┐
│ TradingEngine │   │     Market      │   │      User       │
│ - Buy/Sell    │   │ - Live Crypto   │   │ - Auth          │
│ - Validation  │   │ - Sim Stocks    │   │ - Sessions      │
└───────────────┘   └─────────────────┘   └─────────────────┘
        │                    │                     │
        ▼                    ▼                     ▼
┌───────────────┐   ┌─────────────────┐   ┌─────────────────┐
│   Portfolio   │   │   CoinGecko     │   │   data/*.json   │
│ - Holdings    │   │   API (Live)    │   │   (Storage)     │
└───────────────┘   └─────────────────┘   └─────────────────┘
```

---

## 📁 Project Structure

```
StockMarketApp/
│
├── 📄 CMakeLists.txt           # CMake build configuration
├── 📄 README.md                # This documentation
│
├── 📂 include/                 # Header files
│   ├── ApiServer.h             # HTTP API server class
│   ├── Market.h                # Market data management
│   ├── Portfolio.h             # Portfolio management
│   ├── TradingEngine.h         # Trading logic & validation
│   ├── Transaction.h           # Transaction records
│   ├── User.h                  # User authentication
│   ├── Utils.h                 # Utility functions
│   ├── httplib.h               # HTTP library (cpp-httplib)
│   └── json.h                  # JSON library (nlohmann/json)
│
├── 📂 src/                     # Source files
│   ├── main_web.cpp            # Web server entry point
│   ├── main.cpp                # Console app entry point
│   ├── ApiServer.cpp           # API endpoint implementations
│   ├── Market.cpp              # Market data & pricing
│   ├── Portfolio.cpp           # Portfolio operations
│   ├── TradingEngine.cpp       # Trading engine logic
│   ├── Transaction.cpp         # Transaction handling
│   ├── User.cpp                # User management
│   └── Utils.cpp               # Helper functions
│
├── 📂 web/                     # Frontend files
│   ├── index.html              # Main HTML (single-page app)
│   ├── styles.css              # CSS styles (responsive)
│   └── app.js                  # JavaScript application
│
└── 📂 build/                   # Build output (after compilation)
    ├── TradePro.exe            # Main web server executable
    ├── TradePro_Console.exe    # Console version
    ├── 📂 data/                # User data storage
    └── 📂 web/                 # Copied web files
```

---

## 🛠️ Prerequisites

### Windows

| Requirement | Version | Download |
|-------------|---------|----------|
| **CMake** | 3.14+ | [cmake.org](https://cmake.org/download/) |
| **C++ Compiler** | C++17 support | Visual Studio 2019+ or MinGW-w64 |
| **Git** | Any (optional) | [git-scm.com](https://git-scm.com/) |

### Linux

| Requirement | Version | Install Command |
|-------------|---------|-----------------|
| **CMake** | 3.14+ | `sudo apt install cmake` |
| **GCC** | 8+ | `sudo apt install g++` |
| **libcurl** | Any | `sudo apt install libcurl4-openssl-dev` |

### macOS

| Requirement | Version | Install Command |
|-------------|---------|-----------------|
| **CMake** | 3.14+ | `brew install cmake` |
| **Xcode CLI** | Any | `xcode-select --install` |

---

## 📦 Installation & Build

### Step 1: Get the Source Code

```bash
# If you have the folder, navigate to it
cd StockMarketApp
```

### Step 2: Build the Project

#### 🪟 Windows (Visual Studio)

```powershell
# Open PowerShell or Command Prompt
cd StockMarketApp

# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build (Release mode)
cmake --build . --config Release
```

#### 🪟 Windows (MinGW)

```powershell
cd StockMarketApp
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
mingw32-make
```

#### 🐧 Linux

```bash
# Install dependencies (Ubuntu/Debian)
sudo apt-get update
sudo apt-get install cmake g++ libcurl4-openssl-dev

# Build
cd StockMarketApp
mkdir build && cd build
cmake ..
make -j$(nproc)
```

#### 🍎 macOS

```bash
brew install cmake
cd StockMarketApp
mkdir build && cd build
cmake ..
make -j$(sysctl -n hw.ncpu)
```

### Step 3: Verify Build

After successful build, you should see in `build/` folder:
- `TradePro.exe` (or `TradePro` on Linux/macOS)
- `TradePro_Console.exe`
- `data/` folder
- `web/` folder with HTML, CSS, JS files

---

## 🚀 Running the Application

### Option 1: Web Interface (Recommended)

```bash
# Navigate to build directory
cd build

# Run the server
./TradePro          # Linux/macOS
.\TradePro.exe      # Windows PowerShell
TradePro.exe        # Windows CMD
```

**Expected Output:**
```
╔════════════════════════════════════════════════════════════════╗
║        TradePro - Professional Trading Platform                ║
║                    Version 2.0.0                               ║
╠════════════════════════════════════════════════════════════════╣
║  Server running at: http://localhost:8080                      ║
║  Press Ctrl+C to stop                                          ║
╚════════════════════════════════════════════════════════════════╝
```

**Open your browser to:** http://localhost:8080

### Option 2: Console Interface

```bash
cd build
./TradePro_Console      # Linux/macOS
TradePro_Console.exe    # Windows
```

---

## 🔌 API Reference

### Authentication Endpoints

| Endpoint | Method | Body | Description |
|----------|--------|------|-------------|
| `/api/register` | POST | `{"username": "...", "password": "..."}` | Register new user |
| `/api/login` | POST | `{"username": "...", "password": "..."}` | Login user |

### Market Endpoints

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/api/market` | GET | Get all market data with prices |
| `/api/price-history?symbol=BTC&period=1D` | GET | Get price history |

### Trading Endpoints

| Endpoint | Method | Body | Description |
|----------|--------|------|-------------|
| `/api/trade` | POST | `{"symbol": "BTC", "quantity": 0.5, "action": "buy"}` | Execute trade |
| `/api/deposit` | POST | `{"amount": 1000}` | Deposit funds |
| `/api/withdraw` | POST | `{"amount": 500}` | Withdraw funds |

### Portfolio Endpoints

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/api/portfolio` | GET | Get user holdings & balance |
| `/api/transactions` | GET | Get transaction history |

---

## 📖 User Guide

### Getting Started

1. **Launch the Application**
   - Run `TradePro.exe` from the build folder
   - Open browser to `http://localhost:8080`

2. **Create an Account**
   - Click "Register" tab
   - Enter username and password
   - You'll receive **$10,000** starting balance!

3. **Login**
   - Enter your credentials
   - Click "Login"

### Trading Workflow

1. **View Market** - Dashboard shows overview, Market tab shows detailed prices
2. **Buy Asset** - Click "Buy" button, enter quantity, confirm
3. **Monitor Portfolio** - Track your holdings and P/L
4. **Sell Asset** - Click "Sell" on your holdings
5. **Manage Funds** - Deposit or withdraw as needed

### Supported Assets

**Cryptocurrencies (Live Prices):**
- BTC (Bitcoin), ETH (Ethereum), BNB, SOL, ADA, XRP, DOGE, MATIC

**Stocks (Simulated):**
- AAPL, GOOGL, MSFT, AMZN, META, NVDA, TSLA

---

## ❓ Troubleshooting

| Problem | Solution |
|---------|----------|
| **Port 8080 in use** | Kill other process or change port in code |
| **Can't connect to server** | Check firewall, ensure server is running |
| **Crypto prices not updating** | Check internet connection |
| **Build fails on Windows** | Ensure CMake finds compiler |
| **Build fails on Linux** | Install `libcurl4-openssl-dev` |
| **web folder not found** | Ensure web/ exists next to executable |

### Resetting User Data

Delete files in `build/data/` folder to reset all accounts.

---

## 📝 Libraries Used

| Library | Purpose | License |
|---------|---------|---------|
| **cpp-httplib** | HTTP server | MIT |
| **nlohmann/json** | JSON parsing | MIT |
| **Chart.js** | Frontend charts | MIT |
| **Font Awesome** | Icons | Free tier |

---

<p align="center">
  <b>Happy Trading! 📈</b>
</p>

