#ifndef CATEGORY_H
#define CATEGORY_H

#include <string>

using namespace std;

class Category {
    protected:
    string Name;
    bool Account;
    double Balance;
    public:
    Category(string name, bool account, double balance);
    int SetBalance(double balance);
    int UpdateBalance(double amount);
    double getBalance();
    string getName();
};

#endif