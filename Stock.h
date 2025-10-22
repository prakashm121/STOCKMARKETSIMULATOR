#ifndef STOCK_H
#define STOCK_H

#include <string>
#include <iostream>
using namespace std;

class Stock {
public:
    string company;
    string symbol;
    double currentPrice;
    double previousPrice;
    double priceChange;
    double percentChange;
    int shares;
    double averagePrice;

    // Constructors
    Stock();
    Stock(const string& company, const string& symbol, double initialPrice);
    Stock(const Stock& other);
    
    // Methods
    void updatePrice(double percentageChange);
    void display() const;
    
    // Serialization helpers
    void serialize(ostream& os) const;
    void deserialize(istream& is);
};

#endif // STOCK_H

