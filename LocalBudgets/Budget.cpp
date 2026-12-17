#include <iostream>
#include <fstream>
#include <limits>
#include "Budget.h"

using namespace std;


int LoadBudget(string path) {
    cout << path << endl;

    CategoryManager* categorymanager = new CategoryManager(path);
    TransactionManager* transactionmanager = new TransactionManager(path, categorymanager);

    int choice = 0;
    while (choice != 4) {
        bool reprompt = true;
        while (reprompt) {
            cout << "What would you like to do?" << endl;
            cout << "\t1. View Budget" << endl << "\t2. View Transactions" << endl << "\t3. Add a transaction" << endl << "\t4. Exit" << endl;
            cout << "Choose: ";

            if (!(cin >> choice) || choice <= 0 || choice > 4) {
                cout << "choice must be one of the options above." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } else {
                reprompt = false;
            }
        }

        switch (choice) {
            case 1:
                DisplayBudget(categorymanager);
                break;
            case 2:
                DisplayTransactions(transactionmanager);
                break;
            case 3:
                transactionmanager->AddTransaction();
                break;
            case 4:
                SaveBudget(path, categorymanager, transactionmanager);
                categorymanager->clearCategories();
                transactionmanager->clearTransactions();
                delete categorymanager;
                delete transactionmanager;
                break;
        }
    }

    return 0;
}

int DisplayBudget(CategoryManager* manager) {
    int choice = 0;
    while (choice != 4) {
        vector<Category*> accounts = manager->getAccounts();
        vector<Category*> categories = manager->getCategories();

        cout << "Accounts" << endl;
        for (Category* ptr : accounts) {
            cout << ptr->getName() << " : " << ptr->getBalance() << endl;
        }

        cout << "Categories" << endl;
        for (Category* ptr : categories) {
            cout << ptr->getName() << " : " << ptr->getBalance() << endl;
        }

        bool reprompt = true;
        while (reprompt) {
            cout << "What do you want to do?" << endl;
            cout << "\t1. Add a Category" << endl << "\t2. Delete a category" << endl << "\t3. Balance Categories" << endl << "\t4. Exit" << endl;
            cout << "Choose: ";
            if (!(cin >> choice) || choice <= 0 || choice > 4) {
                cout << "choice must be one of the options above." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } else {
                reprompt = false;
            }
        }

        switch (choice) {
        case 1:
            manager->AddCategory();
            break;
        case 2:
            manager->DeleteCategory();
            break;
        case 3:
            manager->BalanceCategories();
            break;
        case 4:
            break;
        }
    }
    return 0;
}

int DisplayTransactions(TransactionManager* manager) {
    int choice = 0;
    while (choice != 4) {
        vector<Transaction*> transactions = manager->getTransactions();

        cout << "Transactions" << endl;
        for (Transaction* ptr : transactions) {
            cout << ptr->getName() << " : $" << ptr->getAmount() << endl;
        }

        bool reprompt = true;
        while (reprompt) {
            cout << "What do you want to do?" << endl;
            cout << "\t1. Add a Transaction" << endl << "\t2. Delete a Transaction" << endl << "\t3. Clear Transactions" << endl << "\t4. Exit" << endl;
            cout << "Choose: ";
            if (!(cin >> choice) || choice <= 0 || choice > 4) {
                cout << "choice must be one of the options above." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } else {
                reprompt = false;
            }
        }

        switch (choice) {
        case 1:
            manager->AddTransaction();
            break;
        case 2:
            manager->DeleteTransaction();
            break;
        case 3:
            manager->clearTransactions();
            break;
        case 4:
            break;
        }
    }
    return 0;
}

int SaveBudget(string path, CategoryManager* Categories, TransactionManager* Transactions) {
    ofstream file(path);

    if (!file) {
        cerr << "Failed to open file.\n";
        return 1;
    }

    vector<Category*> accounts = Categories->getAccounts();
    vector<Category*> categories = Categories->getCategories();
    vector<Transaction*> transactions = Transactions->getTransactions();

    for (Category* ptr : accounts) {
        file << "Category," << ptr->getName() << ",1," << ptr->getBalance() << endl;
    }

    for (Category* ptr : categories) {
        file << "Category," << ptr->getName() << ",0," << ptr->getBalance() << endl;
    }

    for (Transaction* ptr : transactions) {
        file << "Transaction," << ptr->getName() << "," << ptr->getAmount() << endl;
    }

    return 0;
}