#include <string>
#include "Category.h"

using namespace std;

Category::Category(string name, bool account, double balance) {
    this->Name = name;
    this->Account = account;
    SetBalance(balance);
}

int Category::SetBalance(double balance) {
    this->Balance = balance;
    return 0;
}

double Category::getBalance() {
    return Balance;
}

int Category::UpdateBalance(double amount) {
    this->Balance += amount;
    return 0;
}

string Category::getName() {
    return Name;
}