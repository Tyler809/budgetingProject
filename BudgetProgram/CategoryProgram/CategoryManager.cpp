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
                cin.ignore();
                getline(cin, selection);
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
                cin.ignore();
                getline(cin, selection);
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

int CategoryManager::AddCategory() {
    string name;
    bool account;
    double balance;

    cout << "Enter the name for the new category: ";
    cin.ignore();
    getline(cin, name);

    string acc;
    cout << "Is this an account? (Y/N): ";
    cin >> acc;
    account = acc == "Y";

    cout << "Enter the balance for the category. (balance will be rounded to 2 decimal places): $";

    while (!(cin >> balance)) {
        cout << "Balance must be a number." << endl;
        cout << "Enter the balance for the category. (balance will be rounded to 2 decimal places): $";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    Category* category = new Category(name, account, balance);
    if (account) {
        Accounts.push_back(category);
    } else {
        Categories.push_back(category);
    }

    return 0;
}

int CategoryManager::DeleteCategory() {
    int choice = 0;
    while (choice != 3) {
        for (Category* ptr : Accounts) {
            cout << ptr->getName() << " : $" << ptr->getBalance() << endl;
        }

        cout << "Categories" << endl;
        for (Category* ptr : Categories) {
            cout << ptr->getName() << " : $" << ptr->getBalance() << endl;
        }

        cout << "What do you want to do?" << endl;
        cout << "\t1. Delete an Account" << endl << "\t2. Delete a category" << endl << "\t3. Exit" << endl;
        cout << "Choose: ";
        if (!(cin >> choice) || choice <= 0 || choice > 3) {
            cout << "choice must be one of the options above." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            size_t selection;
            switch (choice) {
            case 1:
                cout << "what Account do you want to delete? Enter the number of the account you want to delete. 1 is the top, 2 is the next, and so on. Enter an invalid input to cancel: ";
                if (!(cin >> selection) || selection <= 0 || selection > Accounts.size()) {
                    cout << "Invalid selection. Canceling deletion." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                } else {
                    selection -= 1;

                    delete Accounts[selection];
                    Accounts.erase(Accounts.begin() + selection);
                }
                break;
            case 2:
                
                cout << "what Category do you want to delete? Enter the number of the category you want to delete. 1 is the top, 2 is the next, and so on. Enter an invalid input to cancel: ";
                if (!(cin >> selection) || selection <= 0 || selection > Categories.size()) {
                    cout << "Invalid selection. Canceling deletion." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                } else {
                    selection -= 1;

                    delete Categories[selection];
                    Categories.erase(Categories.begin() + selection);
                }
                break;
            case 3:
                return 0;
            }
        }
    }
    return 0;
}

int CategoryManager::UpdateCategories(double amount) {
    amount = round ((amount) * 100.0) / 100.0;
    while (amount != 0) {
        cout << "Accounts" << endl;
        for (Category* ptr : Accounts) {
            cout << ptr->getName() << " : $" << ptr->getBalance() << endl;
        }

        if (amount > 0) {
            cout << "You need to add $" << amount << " more to finish the transaction." << endl;
        } else {
            cout << "You need to remove $" << amount * -1 << " more to finish the transaction." << endl;
        }
        string selection;
        string name;
        cout << "What Account would you like to update: ";
        cin.ignore();
        getline(cin, selection);
        cout << "How much do you want to change it by (negative to subtract): ";
        double change;
        if (!(cin >> change)) {
            cout << "choice must be a number" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            for (Category* ptr : Accounts) {
                name = ptr->getName();
                if (name == selection) {
                    ptr->UpdateBalance(change);
                    amount = round((amount - change) * 100.0) / 100.0;
                }
            }
        }
    }
    return 0;
}