#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <iostream>
#include <chrono>
#include <ctime>
using namespace std;

class Transaction {
private:
    string symbol;
    string type;
    int shares;
    double price;
    time_t timestamp;

public:
    // Constructors
    Transaction();
    Transaction(const string& symbol, const string& type, int shares, double price);
    
    // Getters
    string getSymbol() const;
    string getType() const;
    int getShares() const;
    double getPrice() const;
    time_t getTimestamp() const;
    
    // Display methods
    void display() const;
    string getFormattedTimestamp() const;
    
    // Serialization helpers
    void serialize(ostream& os) const;
    void deserialize(istream& is);
};

#endif // TRANSACTION_H
