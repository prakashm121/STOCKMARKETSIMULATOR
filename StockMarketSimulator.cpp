#include <bits/stdc++.h>
#include <thread>
#include <chrono>
#include "Stock.h"
#include "Transaction.h"
using namespace std;

// Global variables
map<string, Stock> market;
map<string, Stock> portfolio;
vector<Transaction> transactionHistory;
double balance = 20000.00;
bool running = true;
const string SAVE_FILE = "portfolio.dat";

// Function declarations
void initializeMarket();
void updateMarketPrices();
void displayMenu();
void viewMarket();
void viewPortfolio();
void buyStock();
void sellStock();
void viewTransaction();
void resetAccount();
void recordTransaction(const string& type, const string& symbol, int shares, double price, double total);
void savePortfolio();
void loadPortfolio();
double calculateAverageBuyPrice(const string& symbol);

int main() {
    initializeMarket();
    loadPortfolio();

    // Main menu loop
    while (running) {
        // Update market prices on each iteration instead of using threads
        updateMarketPrices();
        
        displayMenu();
        try {
            int choice;
            cin >> choice;
            cin.ignore();

            switch (choice) {
                case 1: viewMarket(); break;
                case 2: viewPortfolio(); break;
                case 3: buyStock(); break;
                case 4: sellStock(); break;
                case 5: viewTransaction(); break;
                case 6: resetAccount(); break;
                case 7: 
                    running = false;
                    savePortfolio();
                    cout << "\nThank You for Trading! Your portfolio has been saved." << endl;
                    break;
                default: cout << "Invalid choice. Please try again." << endl;
            }
        } catch (exception& e) {
            cout << "Invalid input. Please try again." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    return 0;
}

void initializeMarket() {
    market["AAPL"] = Stock("Apple Inc.", "AAPL", 227.52);
    market["GOOGL"] = Stock("Alphabet Inc.", "GOOGL", 198.57);
    market["MSFT"] = Stock("Microsoft Corp.", "MSFT", 505.92);
    market["AMZN"] = Stock("Amazon.com", "AMZN", 223.27);
    market["TSLA"] = Stock("Tesla Inc.", "TSLA", 319.72);
    market["META"] = Stock("Meta Platforms", "META", 741.34);
    market["NVDA"] = Stock("NVIDIA Corp.", "NVDA", 172.16);
    market["AMD"] = Stock("Advanced Micro Devices", "AMD", 162.49);
    market["INTC"] = Stock("Intel Corp.", "INTC", 23.73);
    market["IBM"] = Stock("International Business Machines", "IBM", 241.45);
    market["ORCL"] = Stock("Oracle Corp.", "ORCL", 232.31);
    market["CSCO"] = Stock("Cisco Systems", "CSCO", 66.86);
    market["QCOM"] = Stock("Qualcomm Inc.", "QCOM", 154.86);
    market["ADBE"] = Stock("Adobe Inc.", "ADBE", 356.18);
    market["CRM"] = Stock("Salesforce Inc.", "CRM", 247.02);
    market["UBER"] = Stock("Uber Technologies", "UBER", 92.45);
    market["LYFT"] = Stock("Lyft Inc.", "LYFT", 15.13);
    market["BABA"] = Stock("Alibaba Group", "BABA", 119.31);
    market["SHOP"] = Stock("Shopify Inc.", "SHOP", 137.35);
    market["SNAP"] = Stock("Snap Inc.", "SNAP", 7.08);
    market["TWTR"] = Stock("Twitter Inc.", "TWTR", 45.20);
    market["INTU"] = Stock("Intuit Inc.", "INTU", 700.06);
}

void updateMarketPrices() {
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(-4.0, 4.0);

    for (auto& pair : market) {
        Stock& stock = pair.second;
        double change = dis(gen);
        stock.updatePrice(change);

        if (portfolio.find(pair.first) != portfolio.end()) {
            Stock& portfolioStock = portfolio[pair.first];
            portfolioStock.currentPrice = stock.currentPrice;
            portfolioStock.previousPrice = stock.previousPrice;
            portfolioStock.priceChange = stock.priceChange;
            portfolioStock.percentChange = stock.percentChange;
        }
    }
}

void displayMenu() {
    cout << "\n=== Stock Market Simulator ===" << endl;
    cout << "Current Balance : $" << fixed << setprecision(2) << balance << endl;
    cout << "1. View Market" << endl;
    cout << "2. View Portfolio" << endl;
    cout << "3. Buy Stock" << endl;
    cout << "4. Sell Stock" << endl;
    cout << "5. Transaction History" << endl;
    cout << "6. Reset Account" << endl;
    cout << "7. Exit" << endl;
    cout << "\nEnter your choice: ";
}

void viewMarket() {
    cout << "\n=== Current Market ===" << endl;
    printf("%-8s %-30s %-12s %-12s %-12s\n", "Symbol", "Company", "Price", "Change", "Change %");
    cout << string(75, '-') << endl;

    for (const auto& pair : market) {
        const Stock& stock = pair.second;
        string changeColor = stock.priceChange >= 0 ? "\033[32m" : "\033[31m";

        printf("%-8s %-30s $%-11.2f %s%-12.2f\033[0m %s%-12.2f%%\033[0m\n",
               stock.symbol.c_str(),
               stock.company.c_str(),
               stock.currentPrice,
               changeColor.c_str(),
               stock.priceChange,
               changeColor.c_str(),
               stock.percentChange);
    }
}

void viewPortfolio() {
    if (portfolio.empty()) {
        cout << "\nYour portfolio is empty." << endl;
        return;
    }

    for (auto& pair : portfolio) {
        Stock& stock = pair.second;
        if (market.find(pair.first) != market.end()) {
            Stock& marketStock = market[pair.first];
            stock.currentPrice = marketStock.currentPrice;
            stock.previousPrice = marketStock.previousPrice;
            stock.priceChange = marketStock.priceChange;
            stock.percentChange = marketStock.percentChange;
        }
    }

    cout << "\n=== Your Portfolio ===" << endl;
    printf("%-8s %-8s %-15s %-15s %-15s %-15s\n", "Symbol", "Shares", "Purchase Price", "Current Price", "Price Change", "Total P/L");
    cout << string(80, '-') << endl;

    double totalPL = 0;
    double totalInvestment = 0;
    double totalCurrentValue = 0;

    for (const auto& pair : portfolio) {
        const string& symbol = pair.first;
        const Stock& stock = pair.second;
        double purchasePrice = stock.averagePrice;
        double currentPrice = stock.currentPrice;
        int shares = stock.shares;

        double priceChange = currentPrice - purchasePrice;
        double totalChange = priceChange * shares;

        totalInvestment += purchasePrice * shares;
        totalCurrentValue += currentPrice * shares;
        totalPL += totalChange;

        string priceChangeStr = string(priceChange >= 0 ? "+" : "") + 
                              to_string(priceChange).substr(0, to_string(priceChange).find('.') + 3) + 
                              " (" + 
                              string(priceChange >= 0 ? "+" : "") + 
                              to_string((priceChange / purchasePrice) * 100).substr(0, to_string((priceChange / purchasePrice) * 100).find('.') + 3) + 
                              "%)";

        printf("%-8s %-8d $%-14.2f $%-14.2f %-15s $%-14.2f\n",
               symbol.c_str(),
               shares,
               purchasePrice,
               currentPrice,
               priceChangeStr.c_str(),
               totalChange);
    }

    cout << string(80, '-') << endl;
    printf("Total Investment:   $%.2f\n", totalInvestment);
    printf("Current Value:      $%.2f\n", totalCurrentValue);
    printf("Total Profit/Loss:  $%.2f  (%+.2f%%)\n", totalPL, (totalPL/totalInvestment) * 100);
    printf("Available Balance:  $%.2f\n", balance);
}

void buyStock() {
    viewMarket();
    cout << "\nEnter stock symbol to buy: ";
    string symbol;
    getline(cin, symbol);
    transform(symbol.begin(), symbol.end(), symbol.begin(), ::toupper);

    if (market.find(symbol) == market.end()) {
        cout << "Invalid stock symbol." << endl;
        return;
    }

    Stock& marketStock = market[symbol];
    double lockedPrice = marketStock.currentPrice;

    cout << "\nLocked current price: $" << fixed << setprecision(2) << lockedPrice << endl;
    cout << "Enter number of shares to buy: ";

    try {
        int shares;
        cin >> shares;
        cin.ignore();

        if (shares <= 0) {
            cout << "Invalid number of shares." << endl;
            return;
        }

        double cost = shares * lockedPrice;
        if (cost > balance) {
            cout << "Insufficient funds." << endl;
            return;
        }

        balance -= cost;

        if (portfolio.find(symbol) != portfolio.end()) {
            Stock& existing = portfolio[symbol];
            int totalShares = existing.shares + shares;
            double newAveragePrice = ((existing.averagePrice * existing.shares) + (lockedPrice * shares)) / totalShares;
            existing.shares = totalShares;
            existing.averagePrice = newAveragePrice;
        } else {
            Stock newStock = Stock(marketStock);
            newStock.shares = shares;
            newStock.averagePrice = lockedPrice;
            portfolio[symbol] = newStock;
        }

        cout << "\nPurchase successful!" << endl;
        cout << "Bought " << shares << " shares of " << symbol << " at $" << fixed << setprecision(2) << lockedPrice << " per share" << endl;
        cout << "Total cost: $" << fixed << setprecision(2) << cost << endl;
        cout << "Remaining balance: $" << fixed << setprecision(2) << balance << endl;

        recordTransaction("BUY", symbol, shares, lockedPrice, cost);
        savePortfolio();
    } catch (exception& e) {
        cout << "Invalid input." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void sellStock() {
    if (portfolio.empty()) {
        cout << "\nYour Portfolio is empty." << endl;
        return;
    }
    viewMarket();

    cout << "\nEnter stock symbol to sell: ";
    string symbol;
    getline(cin, symbol);

    if (portfolio.find(symbol) == portfolio.end()) {
        cout << "You don't own this stock." << endl;
        return;
    }
    if (market.find(symbol) == market.end()) {
        cout << "Stock not found in the current market." << endl;
        return;
    }

    Stock& marketStock = market[symbol];
    Stock& ownedStock = portfolio[symbol];

    double currentPrice = marketStock.currentPrice;
    cout << "\nLocked current price: $" << fixed << setprecision(2) << currentPrice << endl;
    cout << "Enter number of shares to sell: ";

    try {
        int shares;
        cin >> shares;
        cin.ignore();

        if (shares <= 0 || shares > ownedStock.shares) {
            cout << "Invalid number of shares." << endl;
            return;
        }

        double value = shares * currentPrice;
        balance += value;

        if (shares == ownedStock.shares) {
            portfolio.erase(symbol);
        } else {
            ownedStock.shares -= shares;
        }

        cout << "\nSale successful!" << endl;
        cout << "Sold " << shares << " shares of " << symbol << " at $" << fixed << setprecision(2) << currentPrice << " per share" << endl;
        cout << "Total value: $" << fixed << setprecision(2) << value << endl;
        cout << "New balance: $" << fixed << setprecision(2) << balance << endl;

        recordTransaction("SELL", symbol, shares, currentPrice, value);
        savePortfolio();
    } catch (exception& e) {
        cout << "Invalid input." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void viewTransaction() {
    ifstream file("transactions.txt");
    if (!file.is_open()) {
        cout << "No transaction history found." << endl;
        return;
    }

    cout << "\n=== Transaction History ===" << endl;
    printf("%-20s %-6s %-8s %-8s %-12s %-12s\n", "Date/Time", "Type", "Symbol", "Shares", "Price", "Total");
    cout << string(75, '-') << endl;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string parts[6];
        int i = 0;
        
        while (getline(ss, parts[i], '|') && i < 6) {
            parts[i] = parts[i].substr(0, parts[i].find_last_not_of(' ') + 1);
            i++;
        }

        if (i >= 6) {
            printf("%-20s %-6s %-8s %-8s %-12s %-12s\n",
                   parts[0].c_str(), parts[1].c_str(), parts[2].c_str(),
                   parts[3].c_str(), parts[4].c_str(), parts[5].c_str());
        }
    }
    file.close();
}

void recordTransaction(const string& type, const string& symbol, int shares, double price, double total) {
    ofstream file("transactions.txt", ios::app);
    if (file.is_open()) {
        Transaction transaction(symbol, type, shares, price);
        transaction.serialize(file);
        transactionHistory.push_back(transaction);
        file.close();
    } else {
        cout << "Error recording transaction." << endl;
    }
}

void savePortfolio() {
    try {
        // Update portfolio prices from market
        for (auto& pair : portfolio) {
            Stock& stock = pair.second;
            if (market.find(pair.first) != market.end()) {
                Stock& marketStock = market[pair.first];
                stock.currentPrice = marketStock.currentPrice;
                stock.previousPrice = marketStock.previousPrice;
                stock.priceChange = marketStock.priceChange;
                stock.percentChange = marketStock.percentChange;
            }
        }

        // Save portfolio to file
        ofstream file(SAVE_FILE);
        if (file.is_open()) {
            file << portfolio.size() << endl;
            for (const auto& pair : portfolio) {
                file << pair.first << endl;
                pair.second.serialize(file);
            }
            file << balance << endl;
            file.close();
            cout << "Portfolio saved successfully." << endl;
        }
    } catch (exception& e) {
        cout << "Error saving portfolio: " << e.what() << endl;
    }
}

void loadPortfolio() {
    portfolio.clear();
    balance = 20000.00;

    // Reconstruct from transaction history
    ifstream file("transactions.txt");
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string parts[6];
            int i = 0;
            
            while (getline(ss, parts[i], '|') && i < 6) {
                parts[i] = parts[i].substr(0, parts[i].find_last_not_of(' ') + 1);
                i++;
            }

            if (i >= 5) {
                string type = parts[1];
                string symbol = parts[2];
                int shares = stoi(parts[3]);
                
                string priceStr = parts[4];
                if (priceStr[0] == '$') priceStr = priceStr.substr(1);
                double price = stod(priceStr);
                
                string totalStr = parts[5];
                if (totalStr[0] == '$') totalStr = totalStr.substr(1);
                double total = stod(totalStr);

                if (type == "BUY") {
                    if (portfolio.find(symbol) != portfolio.end()) {
                        Stock& stock = portfolio[symbol];
                        int totalShares = stock.shares + shares;
                        double newAveragePrice = ((stock.averagePrice * stock.shares) + (price * shares)) / totalShares;
                        stock.shares = totalShares;
                        stock.averagePrice = newAveragePrice;
                    } else {
                        Stock stock = Stock(market[symbol]);
                        stock.shares = shares;
                        stock.averagePrice = price;
                        portfolio[symbol] = stock;
                    }
                    balance -= total;
                } else if (type == "SELL") {
                    if (portfolio.find(symbol) != portfolio.end()) {
                        Stock& stock = portfolio[symbol];
                        stock.shares -= shares;
                        if (stock.shares <= 0) {
                            portfolio.erase(symbol);
                        }
                    }
                    balance += total;
                }
            }
        }
        file.close();

        // Update current prices from market
        for (auto& pair : portfolio) {
            Stock& stock = pair.second;
            if (market.find(pair.first) != market.end()) {
                Stock& marketStock = market[pair.first];
                stock.currentPrice = marketStock.currentPrice;
                stock.previousPrice = marketStock.previousPrice;
                stock.priceChange = marketStock.priceChange;
                stock.percentChange = marketStock.percentChange;
            }
        }

        cout << "Portfolio reconstructed from transaction history." << endl;
    } else {
        cout << "No transaction history found. Starting fresh." << endl;
    }
}

void resetAccount() {
    balance = 20000.00;
    portfolio.clear();
    transactionHistory.clear();

    // Clear transaction history file
    ofstream transFile("transactions.txt", ios::trunc);
    transFile.close();

    // Delete portfolio save file
    remove(SAVE_FILE.c_str());

    cout << "\nAccount has been reset to initial state." << endl;
    cout << "New balance: $" << fixed << setprecision(2) << balance << endl;
}

double calculateAverageBuyPrice(const string& symbol) {
    double totalCost = 0;
    int totalShares = 0;

    for (const auto& transaction : transactionHistory) {
        if (transaction.getSymbol() == symbol && transaction.getType() == "BUY") {
            totalCost += transaction.getPrice() * transaction.getShares();
            totalShares += transaction.getShares();
        }
    }
    return totalShares > 0 ? totalCost / totalShares : 0;
}
