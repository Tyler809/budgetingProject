#include <fstream>
#include <sstream>
#include <iostream>
#include <cmath>
#include "TransactionManager.h"

TransactionManager::TransactionManager(string path, CategoryManager* manager) {
    Manager = manager;
    ifstream file(path);

    if (!file.is_open()) {
        cout << "Error: Could not open file." << endl;
    } else {
        string line;
        while (getline(file, line)) {
            string item;
            stringstream ss(line);
            getline(ss, item, ',');
            if(item == "Transaction") {
                string Name;
                string Balance;
                getline(ss, Name, ',');
                getline(ss, Balance, ',');
                double Bal;
                try {
                    Bal = stod(Balance);
                } catch (const invalid_argument& e) {
                    cout << "Balance is not a valid number. setting to 0" << endl;
                    Bal = 0;
                }
                Transaction* transaction = new Transaction(Name, Bal);
                Transactions.push_back(transaction);
            }
        }
    }

}

vector<Transaction*> TransactionManager::getTransactions() {
    return Transactions;
}

int TransactionManager::clearTransactions() {
    for (Transaction* ptr : Transactions) {
        delete ptr;
    }

    Transactions.clear();
    return 0;
}

int TransactionManager::AddTransaction() {
    string name;
    double amount;

    cout << "Enter the name for the new transaction: ";
    cin.ignore();
    getline(cin, name);


    cout << "Enter the amount for the transaction. (amount will be rounded to 2 decimal places) (Positive adds, Negative subtracts): $";

    while (!(cin >> amount)) {
        cout << "Amount must be a number." << endl;
        cout << "Enter the Amount for the transaction. (amount will be rounded to 2 decimal places) (Positive adds, Negative subtracts): $";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    Transaction* transaction = new Transaction(name, amount);
    Transactions.push_back(transaction);

    Manager->UpdateCategories(amount);
    Manager->BalanceCategories();
    return 0;
}

int TransactionManager::DeleteTransaction() {
    int choice = 0;
    while (choice != 2) {
        for (Transaction* ptr : Transactions) {
            cout << ptr->getName() << " : $" << ptr->getAmount() << endl;
        }

        cout << "What do you want to do?" << endl;
        cout << "\t1. Delete a Transaction" << endl << "\t2. Exit" << endl;
        cout << "Choose: ";
        if (!(cin >> choice) || choice <= 0 || choice > 2) {
            cout << "choice must be one of the options above." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            size_t selection;
            switch (choice) {
            case 1:
                cout << "what Transaction do you want to delete? Enter the number of the transaction you want to delete. 1 is the top, 2 is the next, and so on. Enter an invalid input to cancel: ";
                if (!(cin >> selection) || selection <= 0 || selection > Transactions.size()) {
                    cout << "Invalid selection. Canceling deletion." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                } else {
                    selection -= 1;

                    delete Transactions[selection];
                    Transactions.erase(Transactions.begin() + selection);
                }
                break;
            case 2:
                return 0;
            }
        }
    }
    return 0;
}