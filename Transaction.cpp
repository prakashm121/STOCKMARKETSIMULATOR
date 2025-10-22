#include "Transaction.h"
#include <iomanip>
#include <sstream>

// Default constructor
Transaction::Transaction() : symbol(""), type(""), shares(0), price(0.0), timestamp(time(0)) {}

// Parameterized constructor
Transaction::Transaction(const string& symbol, const string& type, int shares, double price)
    : symbol(symbol), type(type), shares(shares), price(price), timestamp(time(0)) {}

// Getters
string Transaction::getSymbol() const { return symbol; }
string Transaction::getType() const { return type; }
int Transaction::getShares() const { return shares; }
double Transaction::getPrice() const { return price; }
time_t Transaction::getTimestamp() const { return timestamp; }

// Display transaction information
void Transaction::display() const {
    cout << "Transaction[type=" << type << ", symbol=" << symbol 
         << ", shares=" << shares << ", price=" << fixed << setprecision(2) << price 
         << ", time=" << getFormattedTimestamp() << "]" << endl;
}

// Get formatted timestamp string
string Transaction::getFormattedTimestamp() const {
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&timestamp));
    return string(buffer);
}

// Serialize transaction data to output stream
void Transaction::serialize(ostream& os) const {
    os << getFormattedTimestamp() << " | ";
    os << type << " | ";
    os << symbol << " | ";
    os << shares << " | ";
    os << "$" << fixed << setprecision(2) << price << " | ";
    os << "$" << fixed << setprecision(2) << (price * shares) << endl;
}

// Deserialize transaction data from input stream
void Transaction::deserialize(istream& is) {
    string line;
    getline(is, line);
    
    // Parse the transaction line
    size_t pos = 0;
    string token;
    string parts[6];
    int partIndex = 0;
    
    size_t start = 0;
    size_t end = line.find(" | ");
    while (end != string::npos && partIndex < 6) {
        parts[partIndex++] = line.substr(start, end - start);
        start = end + 3;
        end = line.find(" | ", start);
    }
    if (partIndex < 6) {
        parts[partIndex] = line.substr(start);
    }
    
    if (partIndex >= 5) {
        // Parse timestamp (we'll just store current time since we can't easily parse back)
        timestamp = time(0);
        type = parts[1];
        symbol = parts[2];
        shares = stoi(parts[3]);
        
        // Parse price (remove $ sign)
        string priceStr = parts[4];
        if (priceStr[0] == '$') {
            priceStr = priceStr.substr(1);
        }
        price = stod(priceStr);
    }
}
