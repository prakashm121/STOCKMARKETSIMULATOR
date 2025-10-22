#include "Stock.h"
#include <iomanip>
#include <sstream>

// Default constructor
Stock::Stock() : company(""), symbol(""), currentPrice(0.0), previousPrice(0.0), 
                priceChange(0.0), percentChange(0.0), shares(0), averagePrice(0.0) {}

// Parameterized constructor
Stock::Stock(const string& company, const string& symbol, double initialPrice) 
    : company(company), symbol(symbol), currentPrice(initialPrice), 
      previousPrice(initialPrice), priceChange(0.0), percentChange(0.0), 
      shares(0), averagePrice(0.0) {}

// Copy constructor
Stock::Stock(const Stock& other)
    : company(other.company), symbol(other.symbol), currentPrice(other.currentPrice),
      previousPrice(other.previousPrice), priceChange(other.priceChange),
      percentChange(other.percentChange), shares(0), averagePrice(0.0) {}

// Update stock price with percentage change
void Stock::updatePrice(double percentageChange) {
    previousPrice = currentPrice;
    currentPrice *= (1 + percentageChange / 100);
    priceChange = currentPrice - previousPrice;
    percentChange = (priceChange / previousPrice) * 100;
}

// Display stock information
void Stock::display() const {
    cout << "Stock[symbol=" << symbol << ", shares=" << shares 
         << ", avgPrice=" << fixed << setprecision(2) << averagePrice 
         << ", currentPrice=" << currentPrice << "]" << endl;
}

// Serialize stock data to output stream
void Stock::serialize(ostream& os) const {
    os << company << endl;
    os << symbol << endl;
    os << currentPrice << endl;
    os << previousPrice << endl;
    os << priceChange << endl;
    os << percentChange << endl;
    os << shares << endl;
    os << averagePrice << endl;
}

// Deserialize stock data from input stream
void Stock::deserialize(istream& is) {
    getline(is, company);
    getline(is, symbol);
    is >> currentPrice;
    is >> previousPrice;
    is >> priceChange;
    is >> percentChange;
    is >> shares;
    is >> averagePrice;
    is.ignore(); // Clear newline
}
