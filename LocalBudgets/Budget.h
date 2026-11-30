#ifndef BUDGET_H
#define BUDGET_H

#include <string>
#include "../BudgetProgram/CategoryProgram/CategoryManager.h"

using namespace std;

int LoadBudget(string path);
int BalanceBudget();
int DisplayBudget(CategoryManager * manager);
int DisplayTransactions();

#endif