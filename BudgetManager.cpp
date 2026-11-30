#include <string>
#include <iostream>
#include "LocalBudgets/Budget.h"

using namespace std;

int SelectBudget();
// int ImportBudget();
// int exportBudget();

int main() {
    SelectBudget();
    return 0;
}

int SelectBudget() {
    string budget = "LocalBudgets/Budgets/test.txt";
    LoadBudget(budget);
    return 0;
}

// int ImportBudget() {}

// int exportBudget() {}