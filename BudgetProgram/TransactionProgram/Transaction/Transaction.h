#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

using namespace std;

class Transaction {
    protected:
    string Name;
    double Amount;
    public:
    Transaction(string name, double amount);
    string getName();
    double getAmount();
};

#endif