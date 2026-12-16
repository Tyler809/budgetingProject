#ifndef TRANSACTIONMANAGER_H
#define TRANSACTIONMANAGER_H

#include <string>
#include <vector>
#include "Transaction/Transaction.h"
#include "../CategoryProgram/CategoryManager.h"

using namespace std;

class TransactionManager {
    protected:
    CategoryManager* Manager;
    vector<Transaction*> Transactions;
    public:
    TransactionManager(string path, CategoryManager* manager);
    int AddTransaction();
    int DeleteTransaction();
    int clearTransactions();
    vector<Transaction*> getTransactions();
};

#endif