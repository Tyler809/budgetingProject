#include <cmath>
#include "Transaction.h"

using namespace std;

Transaction::Transaction(string name, double amount) {
    this->Name = name;
    this->Amount = round((amount) * 100.0) / 100.0;
}

string Transaction::getName() {
    return Name;
}

double Transaction::getAmount() {
    return Amount;
}