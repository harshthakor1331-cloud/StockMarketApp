// TradePro - Professional Trading Platform
const API_BASE = '';

// State
let currentUser = null;
let marketData = { cryptos: [], stocks: [] };
let portfolioData = { cashBalance: 0, totalValue: 0, holdings: [] };
let portfolioHistory = [];
let priceHistory = {};
let selectedAsset = 'BTCUSDT';

// Chart instances
let portfolioChart = null;
let holdingsChart = null;
let priceChart = null;

// Chart colors
const chartColors = [
    '#3b82f6', '#8b5cf6', '#10b981', '#f59e0b', '#ef4444',
    '#06b6d4', '#ec4899', '#14b8a6', '#f97316', '#6366f1'
];

// DOM Elements
const elements = {
    loginModal: document.getElementById('loginModal'),
    app: document.getElementById('app'),
    loginForm: document.getElementById('loginForm'),
    registerForm: document.getElementById('registerForm'),
    authError: document.getElementById('authError'),
    headerBalance: document.getElementById('headerBalance'),
    userName: document.getElementById('userName'),
    tradeSymbol: document.getElementById('tradeSymbol'),
    tradeQuantity: document.getElementById('tradeQuantity'),
    tradeResult: document.getElementById('tradeResult'),
    toast: document.getElementById('toast')
};

// Initialize
document.addEventListener('DOMContentLoaded', async () => {
    setupEventListeners();
    initCharts();
    await checkAuth();
});

// Auth Check
async function checkAuth() {
    try {
        const res = await fetch(`${API_BASE}/api/user`);
        const data = await res.json();
        if (data.loggedIn) {
            currentUser = data.username;
            showApp();
            await loadAllData();
        } else {
            showLogin();
        }
    } catch (e) {
        showLogin();
    }
}

// Event Listeners
function setupEventListeners() {
    // Tab switching for login/register
    document.querySelectorAll('.tab-btn').forEach(btn => {
        btn.addEventListener('click', () => {
            document.querySelectorAll('.tab-btn').forEach(b => b.classList.remove('active'));
            btn.classList.add('active');
            const tab = btn.dataset.tab;
            elements.loginForm.classList.toggle('hidden', tab !== 'login');
            elements.registerForm.classList.toggle('hidden', tab !== 'register');
            elements.authError.classList.add('hidden');
        });
    });

    // Login form
    elements.loginForm.addEventListener('submit', async (e) => {
        e.preventDefault();
        const username = document.getElementById('loginUsername').value;
        const password = document.getElementById('loginPassword').value;
        await login(username, password);
    });

    // Register form
    elements.registerForm.addEventListener('submit', async (e) => {
        e.preventDefault();
        const username = document.getElementById('regUsername').value;
        const password = document.getElementById('regPassword').value;
        const confirm = document.getElementById('regConfirm').value;
        
        if (password !== confirm) {
            showAuthError('Passwords do not match');
            return;
        }
        await register(username, password);
    });

    // Navigation
    document.querySelectorAll('.nav-btn').forEach(btn => {
        btn.addEventListener('click', () => {
            document.querySelectorAll('.nav-btn').forEach(b => b.classList.remove('active'));
            btn.classList.add('active');
            showView(btn.dataset.view);
        });
    });

    // Logout
    document.getElementById('logoutBtn').addEventListener('click', logout);

    // Quick Trade
    document.getElementById('buyBtn').addEventListener('click', () => quickTrade('buy'));
    document.getElementById('sellBtn').addEventListener('click', () => quickTrade('sell'));

    // Refresh prices
    document.getElementById('refreshPrices').addEventListener('click', refreshPrices);

    // Deposit/Withdraw
    document.getElementById('depositBtn').addEventListener('click', () => showFundModal('deposit'));
    document.getElementById('withdrawBtn').addEventListener('click', () => showFundModal('withdraw'));
    document.getElementById('fundConfirmBtn').addEventListener('click', confirmFund);
}

// Auth Functions
async function login(username, password) {
    try {
        const res = await fetch(`${API_BASE}/api/login`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ username, password })
        });
        const data = await res.json();
        if (data.success) {
            currentUser = data.username;
            showApp();
            await loadAllData();
        } else {
            showAuthError(data.message);
        }
    } catch (e) {
        showAuthError('Connection error');
    }
}

async function register(username, password) {
    try {
        const res = await fetch(`${API_BASE}/api/register`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ username, password })
        });
        const data = await res.json();
        if (data.success) {
            currentUser = data.username;
            showApp();
            await loadAllData();
            showToast('Welcome! You received $10,000 virtual cash!', 'success');
        } else {
            showAuthError(data.message);
        }
    } catch (e) {
        showAuthError('Connection error');
    }
}

async function logout() {
    await fetch(`${API_BASE}/api/logout`, { method: 'POST' });
    currentUser = null;
    showLogin();
}

// UI Functions
function showLogin() {
    elements.loginModal.classList.remove('hidden');
    elements.app.classList.add('hidden');
}

function showApp() {
    elements.loginModal.classList.add('hidden');
    elements.app.classList.remove('hidden');
    elements.userName.textContent = currentUser;
}

function showAuthError(msg) {
    elements.authError.textContent = msg;
    elements.authError.classList.remove('hidden');
}

function showView(view) {
    document.querySelectorAll('.view').forEach(v => v.classList.remove('active'));
    document.getElementById(view + 'View').classList.add('active');

    // Load data for specific views
    if (view === 'portfolio') loadPortfolio();
    if (view === 'history') loadTransactions();
    if (view === 'market') loadMarket();
}

function showToast(msg, type = 'success') {
    elements.toast.textContent = msg;
    elements.toast.className = `toast ${type}`;
    elements.toast.classList.remove('hidden');
    setTimeout(() => elements.toast.classList.add('hidden'), 3000);
}

// Data Loading
async function loadAllData() {
    await Promise.all([loadMarket(), loadPortfolio()]);
    updateDashboard();
    refreshAllCharts();
}

async function loadMarket() {
    try {
        const res = await fetch(`${API_BASE}/api/market`);
        marketData = await res.json();
        updateMarketUI();
        updateTradeSelect();
    } catch (e) {
        console.error('Failed to load market data');
    }
}

async function loadPortfolio() {
    try {
        const res = await fetch(`${API_BASE}/api/portfolio`);
        portfolioData = await res.json();
        updatePortfolioUI();
    } catch (e) {
        console.error('Failed to load portfolio');
    }
}

async function loadTransactions() {
    try {
        const res = await fetch(`${API_BASE}/api/transactions`);
        const data = await res.json();
        updateTransactionsUI(data.transactions);
    } catch (e) {
        console.error('Failed to load transactions');
    }
}

async function refreshPrices() {
    document.getElementById('refreshPrices').innerHTML = '<i class="fas fa-spinner fa-spin"></i>';
    await fetch(`${API_BASE}/api/market/refresh`, { method: 'POST' });
    await loadMarket();
    document.getElementById('refreshPrices').innerHTML = '<i class="fas fa-sync-alt"></i>';
    showToast('Prices updated!', 'success');
}

// UI Updates
function updateDashboard() {
    document.getElementById('cashBalance').textContent = formatCurrency(portfolioData.cashBalance);
    document.getElementById('portfolioValue').textContent = formatCurrency(portfolioData.totalValue);
    document.getElementById('totalAssets').textContent = portfolioData.holdings?.length || 0;
    elements.headerBalance.textContent = formatCurrency(portfolioData.cashBalance);
}

function updateMarketUI() {
    // Crypto prices grid
    const cryptoGrid = document.getElementById('cryptoPrices');
    cryptoGrid.innerHTML = marketData.cryptos.map(c => `
        <div class="price-card" onclick="openTradeModal('${c.symbol}', ${c.price}, 'buy')">
            <div class="symbol">${c.symbol.replace('USDT', '')}</div>
            <div class="name">${c.name}</div>
            <div class="price">${formatCurrency(c.price)}</div>
            <div class="change ${c.change >= 0 ? 'up' : 'down'}">
                ${c.change >= 0 ? '+' : ''}${c.change.toFixed(2)}%
            </div>
        </div>
    `).join('');

    // Market tables
    const cryptoTable = document.getElementById('cryptoTable');
    cryptoTable.innerHTML = marketData.cryptos.map(c => `
        <tr onclick="selectAssetForChart('${c.symbol}')" style="cursor: pointer;">
            <td><strong>${c.symbol}</strong> <i class="fas fa-chart-line" style="color: var(--accent-blue); font-size: 0.7rem;"></i></td>
            <td class="hide-mobile">${c.name}</td>
            <td>${formatCurrency(c.price)}</td>
            <td class="${c.change >= 0 ? 'up' : 'down'}" style="color: ${c.change >= 0 ? 'var(--success)' : 'var(--danger)'}">
                ${c.change >= 0 ? '+' : ''}${c.change.toFixed(2)}%
            </td>
            <td>
                <button class="btn btn-sm btn-success" onclick="event.stopPropagation(); openTradeModal('${c.symbol}', ${c.price}, 'buy')">Buy</button>
                <button class="btn btn-sm btn-danger" onclick="event.stopPropagation(); openTradeModal('${c.symbol}', ${c.price}, 'sell')">Sell</button>
            </td>
        </tr>
    `).join('');

    const stockTable = document.getElementById('stockTable');
    stockTable.innerHTML = marketData.stocks.map(s => `
        <tr onclick="selectAssetForChart('${s.symbol}')" style="cursor: pointer;">
            <td><strong>${s.symbol}</strong> <i class="fas fa-chart-line" style="color: var(--accent-blue); font-size: 0.7rem;"></i></td>
            <td class="hide-mobile">${s.name}</td>
            <td>${formatCurrency(s.price)}</td>
            <td class="${s.change >= 0 ? 'up' : 'down'}" style="color: ${s.change >= 0 ? 'var(--success)' : 'var(--danger)'}">
                ${s.change >= 0 ? '+' : ''}${s.change.toFixed(2)}%
            </td>
            <td>
                <button class="btn btn-sm btn-success" onclick="event.stopPropagation(); openTradeModal('${s.symbol}', ${s.price}, 'buy')">Buy</button>
                <button class="btn btn-sm btn-danger" onclick="event.stopPropagation(); openTradeModal('${s.symbol}', ${s.price}, 'sell')">Sell</button>
            </td>
        </tr>
    `).join('');
}

function updatePortfolioUI() {
    // Update dashboard stats
    updateDashboard();

    // Holdings preview
    const preview = document.getElementById('holdingsPreview');
    if (!portfolioData.holdings || portfolioData.holdings.length === 0) {
        preview.innerHTML = '<p style="color: var(--text-secondary); text-align: center; padding: 20px;">No holdings yet. Start trading!</p>';
    } else {
        preview.innerHTML = portfolioData.holdings.map(h => `
            <div class="holding-item">
                <div>
                    <div class="symbol">${h.symbol}</div>
                    <div class="qty">${formatQuantity(h.quantity)} units</div>
                </div>
                <div style="text-align: right;">
                    <div class="value">${formatCurrency(h.value)}</div>
                    <div class="pl ${h.profitLoss >= 0 ? 'up' : 'down'}">
                        ${h.profitLoss >= 0 ? '+' : ''}${h.profitLoss.toFixed(2)}%
                    </div>
                </div>
            </div>
        `).join('');
    }

    // Portfolio view
    document.getElementById('portCash').textContent = formatCurrency(portfolioData.cashBalance);
    const holdingsValue = portfolioData.totalValue - portfolioData.cashBalance;
    document.getElementById('portHoldings').textContent = formatCurrency(holdingsValue);
    document.getElementById('portTotal').textContent = formatCurrency(portfolioData.totalValue);

    // Holdings table
    const table = document.getElementById('holdingsTable');
    if (!portfolioData.holdings || portfolioData.holdings.length === 0) {
        table.innerHTML = '<tr><td colspan="7" style="text-align: center; color: var(--text-secondary);">No holdings</td></tr>';
    } else {
        table.innerHTML = portfolioData.holdings.map(h => `
            <tr>
                <td><strong>${h.symbol}</strong></td>
                <td>${formatQuantity(h.quantity)}</td>
                <td class="hide-mobile">${formatCurrency(h.avgPrice)}</td>
                <td class="hide-mobile">${formatCurrency(h.currentPrice)}</td>
                <td>${formatCurrency(h.value)}</td>
                <td style="color: ${h.profitLoss >= 0 ? 'var(--success)' : 'var(--danger)'}">
                    ${h.profitLoss >= 0 ? '+' : ''}${h.profitLoss.toFixed(2)}%
                </td>
                <td>
                    <button class="btn btn-sm btn-danger" onclick="openTradeModal('${h.symbol}', ${h.currentPrice}, 'sell')">Sell</button>
                </td>
            </tr>
        `).join('');
    }
}

function updateTransactionsUI(transactions) {
    const table = document.getElementById('transactionTable');
    if (!transactions || transactions.length === 0) {
        table.innerHTML = '<tr><td colspan="7" style="text-align: center; color: var(--text-secondary);">No transactions</td></tr>';
    } else {
        table.innerHTML = transactions.reverse().map(t => `
            <tr>
                <td class="hide-mobile">${t.id}</td>
                <td>
                    <span class="badge" style="background: ${t.type === 'BUY' ? 'var(--success)' : t.type === 'SELL' ? 'var(--danger)' : 'var(--accent-blue)'}; padding: 4px 8px; border-radius: 4px;">
                        ${t.type}
                    </span>
                </td>
                <td>${t.symbol}</td>
                <td>${formatQuantity(t.quantity)}</td>
                <td>${formatCurrency(t.price)}</td>
                <td>${formatCurrency(t.total)}</td>
                <td>${t.time}</td>
            </tr>
        `).join('');
    }
}

function updateTradeSelect() {
    const select = elements.tradeSymbol;
    select.innerHTML = '<option value="">Select Asset</option>';

    const cryptoGroup = document.createElement('optgroup');
    cryptoGroup.label = '🪙 Crypto';
    marketData.cryptos.forEach(c => {
        const opt = document.createElement('option');
        opt.value = c.symbol;
        opt.textContent = `${c.symbol} - ${formatCurrency(c.price)}`;
        opt.dataset.price = c.price;
        cryptoGroup.appendChild(opt);
    });
    select.appendChild(cryptoGroup);

    const stockGroup = document.createElement('optgroup');
    stockGroup.label = '📈 Stocks';
    marketData.stocks.forEach(s => {
        const opt = document.createElement('option');
        opt.value = s.symbol;
        opt.textContent = `${s.symbol} - ${formatCurrency(s.price)}`;
        opt.dataset.price = s.price;
        stockGroup.appendChild(opt);
    });
    select.appendChild(stockGroup);
}

// Trading
async function quickTrade(type) {
    const symbol = elements.tradeSymbol.value;
    const quantity = parseFloat(elements.tradeQuantity.value);

    if (!symbol) {
        showTradeResult('Please select an asset', false);
        return;
    }
    if (!quantity || quantity <= 0) {
        showTradeResult('Please enter a valid quantity', false);
        return;
    }

    await executeTrade(symbol, quantity, type);
}

async function executeTrade(symbol, quantity, type) {
    try {
        const res = await fetch(`${API_BASE}/api/trade/${type}`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ symbol, quantity: quantity.toString() })
        });
        const data = await res.json();

        if (data.success) {
            showTradeResult(data.message, true);
            showToast(`${type.toUpperCase()} order executed!`, 'success');
            await loadPortfolio();
            elements.tradeQuantity.value = '';
        } else {
            showTradeResult(data.message, false);
        }
    } catch (e) {
        showTradeResult('Trade failed. Please try again.', false);
    }
}

function showTradeResult(msg, success) {
    elements.tradeResult.textContent = msg;
    elements.tradeResult.className = `trade-result ${success ? 'success' : 'error'}`;
    elements.tradeResult.classList.remove('hidden');
    setTimeout(() => elements.tradeResult.classList.add('hidden'), 5000);
}

// Trade Modal
let currentTradeData = {};

function openTradeModal(symbol, price, type) {
    currentTradeData = { symbol, price, type };

    document.getElementById('tradeModal').classList.remove('hidden');
    document.getElementById('tradeModalTitle').textContent = `${type.toUpperCase()} ${symbol}`;
    document.getElementById('modalSymbol').textContent = symbol;
    document.getElementById('modalPrice').textContent = formatCurrency(price);
    document.getElementById('modalQuantity').value = '';
    document.getElementById('modalTotal').textContent = '$0.00';

    const btn = document.getElementById('modalTradeBtn');
    btn.className = `btn btn-full ${type === 'buy' ? 'btn-success' : 'btn-danger'}`;
    btn.textContent = `Confirm ${type.toUpperCase()}`;
    btn.onclick = () => confirmModalTrade();

    document.getElementById('modalQuantity').oninput = (e) => {
        const qty = parseFloat(e.target.value) || 0;
        document.getElementById('modalTotal').textContent = formatCurrency(qty * price);
    };
}

function closeTradeModal() {
    document.getElementById('tradeModal').classList.add('hidden');
}

async function confirmModalTrade() {
    const quantity = parseFloat(document.getElementById('modalQuantity').value);
    if (!quantity || quantity <= 0) {
        showToast('Enter a valid quantity', 'error');
        return;
    }

    closeTradeModal();
    await executeTrade(currentTradeData.symbol, quantity, currentTradeData.type);
}

// Fund Modal
let fundType = 'deposit';

function showFundModal(type) {
    fundType = type;
    document.getElementById('fundModal').classList.remove('hidden');
    document.getElementById('fundModalTitle').textContent = type === 'deposit' ? 'Deposit Funds' : 'Withdraw Funds';
    document.getElementById('fundAmount').value = '';
}

function closeFundModal() {
    document.getElementById('fundModal').classList.add('hidden');
}

async function confirmFund() {
    const amount = parseFloat(document.getElementById('fundAmount').value);
    if (!amount || amount <= 0) {
        showToast('Enter a valid amount', 'error');
        return;
    }

    try {
        const res = await fetch(`${API_BASE}/api/${fundType}`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ amount: amount.toString() })
        });
        const data = await res.json();

        if (data.success) {
            showToast(data.message, 'success');
            closeFundModal();
            await loadPortfolio();
        } else {
            showToast(data.message, 'error');
        }
    } catch (e) {
        showToast('Operation failed', 'error');
    }
}

// Utilities
function formatCurrency(value) {
    return new Intl.NumberFormat('en-US', {
        style: 'currency',
        currency: 'USD',
        minimumFractionDigits: 2,
        maximumFractionDigits: 2
    }).format(value);
}

function formatQuantity(value) {
    if (value === Math.floor(value)) return value.toString();
    return value.toFixed(6).replace(/\.?0+$/, '');
}

// ===== CHARTS =====

// Initialize all charts
function initCharts() {
    // Common chart options
    Chart.defaults.color = '#9ca3af';
    Chart.defaults.borderColor = 'rgba(255, 255, 255, 0.1)';

    initPortfolioChart();
    initHoldingsChart();
    initPriceChart();
    setupChartEventListeners();
}

// Portfolio Performance Chart
function initPortfolioChart() {
    const ctx = document.getElementById('portfolioChart');
    if (!ctx) return;

    portfolioChart = new Chart(ctx, {
        type: 'line',
        data: {
            labels: [],
            datasets: [{
                label: 'Portfolio Value',
                data: [],
                borderColor: '#3b82f6',
                backgroundColor: 'rgba(59, 130, 246, 0.1)',
                fill: true,
                tension: 0.4,
                pointRadius: 0,
                pointHoverRadius: 6,
                pointHoverBackgroundColor: '#3b82f6',
                borderWidth: 2
            }]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            interaction: { intersect: false, mode: 'index' },
            plugins: {
                legend: { display: false },
                tooltip: {
                    backgroundColor: 'rgba(17, 24, 39, 0.9)',
                    titleColor: '#fff',
                    bodyColor: '#9ca3af',
                    borderColor: 'rgba(255, 255, 255, 0.1)',
                    borderWidth: 1,
                    padding: 12,
                    displayColors: false,
                    callbacks: {
                        label: (ctx) => formatCurrency(ctx.raw)
                    }
                }
            },
            scales: {
                x: {
                    grid: { display: false },
                    ticks: { maxTicksLimit: 8 }
                },
                y: {
                    grid: { color: 'rgba(255, 255, 255, 0.05)' },
                    ticks: {
                        callback: (val) => '$' + val.toLocaleString()
                    }
                }
            }
        }
    });
}

// Holdings Distribution Chart
function initHoldingsChart() {
    const ctx = document.getElementById('holdingsChart');
    if (!ctx) return;

    holdingsChart = new Chart(ctx, {
        type: 'doughnut',
        data: {
            labels: ['Cash'],
            datasets: [{
                data: [100],
                backgroundColor: chartColors,
                borderColor: '#0a0e17',
                borderWidth: 3,
                hoverOffset: 8
            }]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            cutout: '65%',
            plugins: {
                legend: { display: false },
                tooltip: {
                    backgroundColor: 'rgba(17, 24, 39, 0.9)',
                    padding: 12,
                    callbacks: {
                        label: (ctx) => {
                            const pct = ((ctx.raw / ctx.dataset.data.reduce((a,b) => a+b, 0)) * 100).toFixed(1);
                            return `${ctx.label}: ${formatCurrency(ctx.raw)} (${pct}%)`;
                        }
                    }
                }
            }
        }
    });
}

// Price Chart for selected asset
function initPriceChart() {
    const ctx = document.getElementById('priceChart');
    if (!ctx) return;

    priceChart = new Chart(ctx, {
        type: 'line',
        data: {
            labels: [],
            datasets: [{
                label: 'Price',
                data: [],
                borderColor: '#10b981',
                backgroundColor: 'rgba(16, 185, 129, 0.1)',
                fill: true,
                tension: 0.4,
                pointRadius: 0,
                pointHoverRadius: 6,
                pointHoverBackgroundColor: '#10b981',
                borderWidth: 2
            }]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            interaction: { intersect: false, mode: 'index' },
            plugins: {
                legend: { display: false },
                tooltip: {
                    backgroundColor: 'rgba(17, 24, 39, 0.9)',
                    padding: 12,
                    displayColors: false,
                    callbacks: {
                        label: (ctx) => formatCurrency(ctx.raw)
                    }
                }
            },
            scales: {
                x: { grid: { display: false }, ticks: { maxTicksLimit: 10 } },
                y: {
                    grid: { color: 'rgba(255, 255, 255, 0.05)' },
                    ticks: { callback: (val) => '$' + val.toLocaleString() }
                }
            }
        }
    });
}

// Setup chart event listeners
function setupChartEventListeners() {
    // Period buttons for portfolio chart
    document.querySelectorAll('.period-btn[data-period]').forEach(btn => {
        btn.addEventListener('click', () => {
            document.querySelectorAll('.period-btn[data-period]').forEach(b => b.classList.remove('active'));
            btn.classList.add('active');
            updatePortfolioChart(btn.dataset.period);
        });
    });

    // Period buttons for price chart
    document.querySelectorAll('.period-btn[data-chart-period]').forEach(btn => {
        btn.addEventListener('click', () => {
            document.querySelectorAll('.period-btn[data-chart-period]').forEach(b => b.classList.remove('active'));
            btn.classList.add('active');
            updatePriceChart(selectedAsset, btn.dataset.chartPeriod);
        });
    });
}

// Generate simulated portfolio history
function generatePortfolioHistory(period) {
    const now = Date.now();
    const points = period === '1D' ? 24 : period === '1W' ? 7 : 30;
    const interval = period === '1D' ? 3600000 : 86400000; // 1 hour or 1 day

    const history = [];
    let baseValue = portfolioData.totalValue || 10000;

    for (let i = points; i >= 0; i--) {
        const time = new Date(now - i * interval);
        const variance = (Math.random() - 0.48) * baseValue * 0.02; // Slight upward bias
        const value = Math.max(baseValue * 0.8, baseValue + variance);
        baseValue = value;

        history.push({
            time: period === '1D'
                ? time.toLocaleTimeString([], {hour: '2-digit', minute:'2-digit'})
                : time.toLocaleDateString([], {month: 'short', day: 'numeric'}),
            value: value
        });
    }

    // Ensure last point is current portfolio value
    if (history.length > 0) {
        history[history.length - 1].value = portfolioData.totalValue || 10000;
    }

    return history;
}

// Update Portfolio Chart
function updatePortfolioChart(period = '1D') {
    if (!portfolioChart) return;

    const history = generatePortfolioHistory(period);

    portfolioChart.data.labels = history.map(h => h.time);
    portfolioChart.data.datasets[0].data = history.map(h => h.value);

    // Calculate change
    if (history.length > 1) {
        const startVal = history[0].value;
        const endVal = history[history.length - 1].value;
        const change = endVal - startVal;
        const pctChange = ((change / startVal) * 100).toFixed(2);

        const todayChangeEl = document.getElementById('todayChange');
        const totalPLEl = document.getElementById('totalPL');

        if (todayChangeEl) {
            todayChangeEl.textContent = (change >= 0 ? '+' : '') + formatCurrency(change);
            todayChangeEl.className = 'stat-value ' + (change >= 0 ? 'green' : 'red');
        }
        if (totalPLEl) {
            const totalPL = portfolioData.totalValue - 10000; // Starting balance
            totalPLEl.textContent = (totalPL >= 0 ? '+' : '') + formatCurrency(totalPL);
            totalPLEl.className = 'stat-value ' + (totalPL >= 0 ? 'green' : 'red');
        }
    }

    portfolioChart.update('none');
}

// Update Holdings Chart
function updateHoldingsChart() {
    if (!holdingsChart) return;

    const labels = ['Cash'];
    const data = [portfolioData.cashBalance || 0];

    if (portfolioData.holdings && portfolioData.holdings.length > 0) {
        portfolioData.holdings.forEach(h => {
            labels.push(h.symbol.replace('USDT', ''));
            data.push(h.value || 0);
        });
    }

    holdingsChart.data.labels = labels;
    holdingsChart.data.datasets[0].data = data;
    holdingsChart.update('none');

    // Update legend
    updateHoldingsLegend(labels, data);
}

// Update Holdings Legend
function updateHoldingsLegend(labels, data) {
    const legendEl = document.getElementById('holdingsLegend');
    if (!legendEl) return;

    const total = data.reduce((a, b) => a + b, 0);

    legendEl.innerHTML = labels.map((label, i) => {
        const pct = total > 0 ? ((data[i] / total) * 100).toFixed(1) : 0;
        return `
            <div class="legend-item">
                <span class="legend-color" style="background: ${chartColors[i % chartColors.length]}"></span>
                <span class="legend-label">${label}</span>
                <span class="legend-value">${pct}%</span>
            </div>
        `;
    }).join('');
}

// Generate simulated price history
function generatePriceHistory(symbol, period) {
    const now = Date.now();
    const points = period === '1H' ? 60 : period === '1D' ? 24 : period === '1W' ? 7 * 24 : 30;
    const interval = period === '1H' ? 60000 : period === '1D' ? 3600000 : 3600000;

    // Find current price
    let currentPrice = 100;
    const allAssets = [...(marketData.cryptos || []), ...(marketData.stocks || [])];
    const asset = allAssets.find(a => a.symbol === symbol);
    if (asset) currentPrice = asset.price;

    const history = [];
    let price = currentPrice * (0.95 + Math.random() * 0.1); // Start slightly different

    for (let i = points; i >= 0; i--) {
        const time = new Date(now - i * interval);
        const variance = (Math.random() - 0.5) * price * 0.01;
        price = Math.max(price * 0.9, price + variance);

        let timeLabel;
        if (period === '1H') {
            timeLabel = time.toLocaleTimeString([], {hour: '2-digit', minute:'2-digit'});
        } else if (period === '1D') {
            timeLabel = time.toLocaleTimeString([], {hour: '2-digit', minute:'2-digit'});
        } else {
            timeLabel = time.toLocaleDateString([], {month: 'short', day: 'numeric'});
        }

        history.push({ time: timeLabel, price });
    }

    // Ensure last point is current price
    if (history.length > 0 && asset) {
        history[history.length - 1].price = asset.price;
    }

    return history;
}

// Update Price Chart
function updatePriceChart(symbol, period = '1D') {
    if (!priceChart) return;

    selectedAsset = symbol;
    const history = generatePriceHistory(symbol, period);

    priceChart.data.labels = history.map(h => h.time);
    priceChart.data.datasets[0].data = history.map(h => h.price);

    // Determine if price went up or down
    if (history.length > 1) {
        const startPrice = history[0].price;
        const endPrice = history[history.length - 1].price;
        const isUp = endPrice >= startPrice;

        priceChart.data.datasets[0].borderColor = isUp ? '#10b981' : '#ef4444';
        priceChart.data.datasets[0].backgroundColor = isUp
            ? 'rgba(16, 185, 129, 0.1)'
            : 'rgba(239, 68, 68, 0.1)';
        priceChart.data.datasets[0].pointHoverBackgroundColor = isUp ? '#10b981' : '#ef4444';

        // Update header info
        const titleEl = document.getElementById('priceChartTitle');
        const priceEl = document.getElementById('priceChartPrice');
        const changeEl = document.getElementById('priceChartChange');

        const allAssets = [...(marketData.cryptos || []), ...(marketData.stocks || [])];
        const asset = allAssets.find(a => a.symbol === symbol);

        if (titleEl && asset) {
            const icon = asset.isCrypto ? 'fab fa-bitcoin' : 'fas fa-building';
            titleEl.innerHTML = `<i class="${icon}"></i> ${symbol}`;
        }
        if (priceEl) priceEl.textContent = formatCurrency(endPrice);
        if (changeEl) {
            const change = ((endPrice - startPrice) / startPrice * 100).toFixed(2);
            changeEl.textContent = (change >= 0 ? '+' : '') + change + '%';
            changeEl.className = 'chart-change ' + (change >= 0 ? 'green' : 'red');
        }
    }

    priceChart.update('none');
}

// Select asset for price chart (called from market table)
function selectAssetForChart(symbol) {
    selectedAsset = symbol;
    const activeBtn = document.querySelector('.period-btn[data-chart-period].active');
    const period = activeBtn ? activeBtn.dataset.chartPeriod : '1D';
    updatePriceChart(symbol, period);

    // Scroll to chart if in market view
    const chartPanel = document.querySelector('.price-chart-panel');
    if (chartPanel) {
        chartPanel.scrollIntoView({ behavior: 'smooth', block: 'start' });
    }
}

// Refresh all charts
function refreshAllCharts() {
    updatePortfolioChart();
    updateHoldingsChart();
    updatePriceChart(selectedAsset);
}

// Auto-refresh prices every 30 seconds
setInterval(async () => {
    if (currentUser) {
        await loadMarket();
        await loadPortfolio();
        refreshAllCharts();
    }
}, 30000);

