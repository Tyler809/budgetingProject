#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include "BudgetManager.h"
#include "BudgetProgram/CategoryProgram/CategoryManager.h"
#include "BudgetProgram/TransactionProgram/TransactionManager.h"

using namespace std;
namespace fs = filesystem;

int test_add_category(CategoryManager* manager);
int test_delete_category(CategoryManager* manager);
int test_balance_budget(CategoryManager* manager);
int test_add_transaction(CategoryManager* categorymanager, TransactionManager* transactionmanager);
int test_import_budget();
int test_export_budget();

int main() {
    int results[6];
    results[0] = test_import_budget();
    results[1] = test_export_budget();
    CategoryManager* categorymanager = new CategoryManager("LocalBudgets/Budgets/TestFile.txt");
    results[2] = test_balance_budget(categorymanager);
    results[3] = test_add_category(categorymanager);
    results[4] = test_delete_category(categorymanager);
    TransactionManager* transactionmanager = new TransactionManager("LocalBudgets/Budgets/TestFile.txt", categorymanager);
    results[5] = test_add_transaction(categorymanager, transactionmanager);
    categorymanager->clearCategories();
    transactionmanager->clearTransactions();
    delete transactionmanager;
    delete categorymanager;

    cout << endl << endl;
    for (int i : results) {
        cout << i << endl;
    }

    return 0;
}

int test_import_budget() {
    cout << "Testing Import" << endl;

    ofstream write("C:/files/TestFile.txt");

    if (!write) {
        cout << "The test file could not be created. Import failed." << endl;
        return 1;
    }

    write << "Category,test 1,1,129.58" << endl;
    write << "Category,test3,1,150.19" << endl;
    write << "Category,test4,1,120.95" << endl;
    write << "Category,test2,0,0" << endl;
    write << "Transaction,Transaction1,100.53" << endl;
    write << "Transaction,Transaction3,67.69" << endl;
    write << "Transaction,Transaction4,10.21" << endl;
    write << "Transaction,Transaction5,38.05" << endl;
    write << "Transaction,Test this transaction,100.01" << endl;

    write.close();

    istringstream fakeInput("\nC:/files/TestFile.txt\n");
    streambuf* originalCinBuffer = cin.rdbuf(fakeInput.rdbuf());

    ImportBudget();

    cin.rdbuf(originalCinBuffer);

    fs::path cleanup = "C:/files/TestFile.txt";

    try {
        fs::remove(cleanup);
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Error deleting file: " << e.what() << '\n';
    }

    ifstream testfile("LocalBudgets/Budgets/TestFile.txt");
    if (!testfile.is_open()) {
        cout << "Import Failed file not found." << endl;
        return 1;
    }

    string line;
    getline(testfile, line);
    if (line != "Category,test 1,1,129.58") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Category,test3,1,150.19") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Category,test4,1,120.95") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Category,test2,0,0") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Transaction,Transaction1,100.53") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Transaction,Transaction3,67.69") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Transaction,Transaction4,10.21") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Transaction,Transaction5,38.05") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Transaction,Test this transaction,100.01") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }

    cout << "Import successful" << endl;
    return 0;
}

int test_export_budget() {
    cout << "Testing Export" << endl;
    istringstream fakeInput("\nTestFile.txt\nC:/files/\n");
    streambuf* originalCinBuffer = cin.rdbuf(fakeInput.rdbuf());

    exportBudget();

    cin.rdbuf(originalCinBuffer);

    ifstream testfile("C:/files/TestFile.txt");
    if (!testfile.is_open()) {
        cout << "Import Failed file not found." << endl;
        return 1;
    }

    string line;
    getline(testfile, line);
    if (line != "Category,test 1,1,129.58") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Category,test3,1,150.19") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Category,test4,1,120.95") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Category,test2,0,0") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Transaction,Transaction1,100.53") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Transaction,Transaction3,67.69") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Transaction,Transaction4,10.21") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Transaction,Transaction5,38.05") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "Transaction,Test this transaction,100.01") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }
    getline(testfile, line);
    if (line != "") {
        cout << "Import Failed file not correct" << endl;
        return 1;
    }

    testfile.close();

    fs::path cleanup = "C:/files/TestFile.txt";

    try {
        fs::remove(cleanup);
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Error deleting file: " << e.what() << '\n';
    }

    cout << "Export Successful" << endl;
    return 0;
}


int test_balance_budget(CategoryManager* manager) {
    cout << "Testing balance Budget" << endl;

    istringstream fakeInput("\n1\ntest 1\n-115.23\n2\ntest2\n285.49\n");
    streambuf* originalCinBuffer = cin.rdbuf(fakeInput.rdbuf());

    manager->BalanceCategories();

    vector<Category*> testAccounts = manager->getAccounts();
    vector<Category*> testCategories = manager->getCategories();

    if (testAccounts.size() != 3 && testCategories.size() != 1) {
        cout << "categories not correct. Balance Budget Failed." << endl;
        return 1;
    }

    if (testAccounts[0]->getBalance() != 14.35) {
        cout << "categories not correct. Balance Budget Failed." << endl;
        return 1;
    }if (testAccounts[1]->getBalance() != 150.19) {
        cout << "categories not correct. Balance Budget Failed." << endl;
        return 1;
    }if (testAccounts[2]->getBalance() != 120.95) {
        cout << "categories not correct. Balance Budget Failed." << endl;
        return 1;
    }if (testCategories[0]->getBalance() != 285.49) {
        cout << "categories not correct. Balance Budget Failed." << endl;
        return 1;
    }

    cout << "Balance Budget Succeded." << endl;

    cin.rdbuf(originalCinBuffer);

    return 0;
}

int test_add_category(CategoryManager* manager) {
    cout << "Testing Add Category" << endl;

    istringstream fakeInput("\nTest Add Account\nY\n54.21\n");
    streambuf* originalCinBuffer = cin.rdbuf(fakeInput.rdbuf());

    manager->AddCategory();

    cin.rdbuf(originalCinBuffer);

    cout << endl;
    
    istringstream fakeInput2("\nTest Add Category\nN\n10.93\n");
    streambuf* originalCinBuffer2 = cin.rdbuf(fakeInput2.rdbuf());

    manager->AddCategory();

    cin.rdbuf(originalCinBuffer2);

    cout << endl;

    vector<Category*> testAccounts = manager->getAccounts();
    vector<Category*> testCategories = manager->getCategories();

    if (testAccounts.size() != 4 && testCategories.size() != 2) {
        cout << "categories not correct. Add Category Failed." << endl;
        return 1;
    }

    if (testAccounts[0]->getBalance() != 14.35) {
        cout << "categories not correct. Add Category Failed." << endl;
        return 1;
    }if (testAccounts[1]->getBalance() != 150.19) {
        cout << "categories not correct. Add Category Failed." << endl;
        return 1;
    }if (testAccounts[2]->getBalance() != 120.95) {
        cout << "categories not correct. Add Category Failed." << endl;
        return 1;
    }if (testAccounts[3]->getBalance() != 54.21 && testAccounts[3]->getName() == "Test Add Account") {
        cout << "categories not correct. Add Category Failed." << endl;
        return 1;
    }if (testCategories[0]->getBalance() != 285.49) {
        cout << "categories not correct. Add Category Failed." << endl;
        return 1;
    }if (testCategories[1]->getBalance() != 10.93 && testCategories[1]->getName() == "Test Add Category") {
        cout << "categories not correct. Add Category Failed." << endl;
        return 1;
    }

    cout << "Add Category Succeded." << endl;

    return 0;
}

int test_delete_category(CategoryManager* manager) {
    cout << "Testing Delete Category" << endl;

    istringstream fakeInput("\n1\n3\n2\n1\n1\napple\n3\n");
    streambuf* originalCinBuffer = cin.rdbuf(fakeInput.rdbuf());

    manager->DeleteCategory();

    cin.rdbuf(originalCinBuffer);

    cout << endl;

    vector<Category*> testAccounts = manager->getAccounts();
    vector<Category*> testCategories = manager->getCategories();

    if (testAccounts.size() != 3 && testCategories.size() != 1) {
        cout << "categories not correct. Delete Category Failed." << endl;
        return 1;
    }

    if (testAccounts[0]->getBalance() != 14.35) {
        cout << "categories not correct. Delete Category Failed." << endl;
        return 1;
    }if (testAccounts[1]->getBalance() != 150.19) {
        cout << "categories not correct. Delete Category Failed." << endl;
        return 1;
    }if (testAccounts[2]->getBalance() != 54.21) {
        cout << "categories not correct. Delete Category Failed." << endl;
        return 1;
    }if (testCategories[0]->getBalance() != 10.93) {
        cout << "categories not correct. Delete Category Failed." << endl;
        return 1;
    }

    cout << "Delete Category Succeded." << endl;

    return 0;
}

int test_add_transaction(CategoryManager* categorymanager, TransactionManager* transactionmanager) {
    cout << "Testing Add Transaction" << endl;

    istringstream fakeInput("\nTest Add Transaction\n-174.96\ntest 1\n-14\ntest3\n-150.16\nTest Add Account\n-10.8\n3\n");
    streambuf* originalCinBuffer = cin.rdbuf(fakeInput.rdbuf());

    transactionmanager->AddTransaction();

    cin.rdbuf(originalCinBuffer);

    cout << endl;

    vector<Category*> testAccounts = categorymanager->getAccounts();
    vector<Transaction*> testTransactions = transactionmanager->getTransactions();

    if (testAccounts.size() != 3 && testTransactions.size() != 6) {
        cout << "categories not correct. Add Transaction Failed." << endl;
        return 1;
    }

    if (testAccounts[0]->getBalance() != 0.35) {
        cout << "categories not correct. Add Transaction Failed." << endl;
        return 1;
    }if (testAccounts[1]->getBalance() != 0.03) {
        cout << "categories not correct. Add Transaction Failed." << endl;
        return 1;
    }if (testAccounts[2]->getBalance() != 43.41) {
        cout << "categories not correct. Add Transaction Failed." << endl;
        return 1;
    }if (testTransactions[0]->getAmount() != 100.53) {
        cout << "categories not correct. Add Transaction Failed." << endl;
        return 1;
    }if (testTransactions[1]->getAmount() != 67.69) {
        cout << "categories not correct. Add Transaction Failed." << endl;
        return 1;
    }if (testTransactions[2]->getAmount() != 10.21) {
        cout << "categories not correct. Add Transaction Failed." << endl;
        return 1;
    }if (testTransactions[3]->getAmount() != 38.05) {
        cout << "categories not correct. Add Transaction Failed." << endl;
        return 1;
    }if (testTransactions[4]->getAmount() != 100.01) {
        cout << "categories not correct. Add Transaction Failed." << endl;
        return 1;
    }if (testTransactions[5]->getAmount() != -174.96 && testTransactions[5]->getName() == "Test Add Transaction") {
        cout << "categories not correct. Add Transaction Failed." << endl;
        return 1;
    }

    cout << "Add Transaction Succeded." << endl;

    fs::path cleanup = "LocalBudgets/Budgets/TestFile.txt";

    try {
        fs::remove(cleanup);
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Error deleting file: " << e.what() << '\n';
    }

    return 0;
}