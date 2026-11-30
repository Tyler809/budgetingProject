#include <fstream>
#include <sstream>
#include <iostream>
#include <cmath>
#include "CategoryManager.h"

using namespace std;

CategoryManager::CategoryManager(string path) {
    ifstream file(path);

    if (!file.is_open()) {
        cout << "Error: Could not open file." << endl;
    } else {
        string line;
        while (getline(file, line)) {
            string item;
            stringstream ss(line);
            getline(ss, item, ',');
            if(item == "Category") {
                string Name;
                string Account;
                string Balance;
                getline(ss, Name, ',');
                getline(ss, Account, ',');
                getline(ss, Balance, ',');
                double Bal;
                try {
                    Bal = stod(Balance);
                } catch (const invalid_argument& e) {
                    cout << "Balance is not a valid number. setting to 0" << endl;
                    Bal = 0;
                }
                bool Acc = Account == "1";
                Category* category = new Category(Name, Acc, Bal);
                if (Acc) {
                    Accounts.push_back(category);
                } else {
                    Categories.push_back(category);
                }
            }
        }
    }

}

int CategoryManager::clearCategories() {
    for (Category* ptr : Accounts) {
        delete ptr;
    }

    for (Category* ptr : Categories) {
        delete ptr;
    }

    Accounts.clear();
    Categories.clear();
    return 0;
}

vector<Category*> CategoryManager::getAccounts() {
    return Accounts;
}

vector<Category*> CategoryManager::getCategories() {
    return Categories;
}

int CategoryManager::BalanceCategories() {
    bool balanced = false;
    while (!(balanced)) {
        cout << "Accounts" << endl;
        double AccountsTotal = 0;
        for (Category* ptr : Accounts) {
            AccountsTotal = round((AccountsTotal + ptr->getBalance()) * 100.0) / 100.0;
            cout << ptr->getName() << " : $" << ptr->getBalance() << endl;
        }

        double CategoriesTotal = 0;
        cout << "Categories" << endl;
        for (Category* ptr : Categories) {
            CategoriesTotal = round((CategoriesTotal + ptr->getBalance()) * 100.0) / 100.0;
            cout << ptr->getName() << " : $" << ptr->getBalance() << endl;
        }

        double error = round((AccountsTotal - CategoriesTotal) * 100.0) / 100.0;

        if (error == 0) {
            return 0;
        }

        int choice = 0;
        if (error < 0) {
            error *= -1;
            cout << "Your categories are overdrafted by $" << error << endl;
        } else {
            cout << "Your categories are underdrafted by $" << error << endl;
        }
        cout << "What do you want to do?" << endl;
        cout << "\t1. Update an Account" << endl << "\t2. Update a category" << endl << "\t3. Exit" << endl;
        cout << "Choose: ";
        if (!(cin >> choice) || choice <= 0 || choice > 3) {
            cout << "choice must be one of the options above." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            string selection;
            double amount;
            string name;
            switch (choice) {
            case 1:
                cout << "What Account would you like to update: ";
                cin >> selection;
                cout << "How much do you want to change it by (negative to subtract): ";
                if (!(cin >> amount)) {
                    cout << "choice must be a number" << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                } else {
                    for (Category* ptr : Accounts) {
                        name = ptr->getName();
                        if (name == selection) {
                            ptr->UpdateBalance(amount);
                        }
                    }
                }
                break;
            case 2:
                cout << "What Category would you like to update: ";
                cin >> selection;
                cout << "How much do you want to change it by (negative to subtract): ";
                if (!(cin >> amount)) {
                    cout << "choice must be a number" << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                } else {
                    for (Category* ptr : Categories) {
                        name = ptr->getName();
                        if (name == selection) {
                            ptr->UpdateBalance(amount);
                        }
                    }
                }
                break;
            case 3:
                return 0;
            }
        }
    }

    return 0;
}