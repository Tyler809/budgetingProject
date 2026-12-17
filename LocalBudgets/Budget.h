#ifndef BUDGET_H
#define BUDGET_H

#include <string>
#include "../BudgetProgram/CategoryProgram/CategoryManager.h"
#include "../BudgetProgram/TransactionProgram/TransactionManager.h"

using namespace std;

int LoadBudget(string path);
int DisplayBudget(CategoryManager * manager);
int DisplayTransactions(TransactionManager* manager);
int SaveBudget(string path, CategoryManager* Categories, TransactionManager* Transactions);

#endif