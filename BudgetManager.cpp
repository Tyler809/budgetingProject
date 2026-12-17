#include <string>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include "LocalBudgets/Budget.h"

using namespace std;
namespace fs = std::filesystem;

int SelectBudget();
int ImportBudget();
int exportBudget();
int CreateBudget();

int main() {
    while (true) {
        int choice;
        bool reprompt = true;
        while (reprompt) {
            cout << "What do you want to do?" << endl;
            cout << "\t1. Open Budget" << endl << "\t2. Import Budget" << endl << "\t3. Export Budget" << endl << "\t4. Create New Budget" << endl << "\t5. Exit" << endl;
            cout << "Choose: ";
            if (!(cin >> choice) || choice <= 0 || choice > 5) {
                cout << "choice must be one of the options above." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } else {
                reprompt = false;
            }
        }

        switch (choice) {
        case 1:
            SelectBudget();
            break;
        case 2:
            ImportBudget();
            break;
        case 3:
            exportBudget();
            break;
        case 4:
            CreateBudget();
            break;
        case 5:
            return 0;
        }
    }
}

int SelectBudget() {
    fs::path dir_path = "./LocalBudgets/Budgets";
    vector<fs::path> txt_files;

    try {
        for (const auto& entry : fs::directory_iterator(dir_path)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                txt_files.push_back(entry.path());
            }
        }
    } catch (const fs::filesystem_error& e) {
        cerr << "Filesystem error: " << e.what() << '\n';
    }

    // Print results
    for (const auto& file : txt_files) {
        cout << file.filename().string() << endl;
    }

    cout << "What file do you want to open: ";
    string selection;
    cin.ignore();
    getline(cin, selection);

    string budget = "LocalBudgets/Budgets/" + selection;
    ifstream file(budget);

    if (file.is_open()) {
        LoadBudget(budget);
    } else {
        std::cout << "File does not exist.\n";
    }
    return 0;
}

int ImportBudget() {
    cout << "Please copy the path to the file you would like to import and paste it without quotes." << endl << "Path: ";
    string selection;
    cin.ignore();
    getline(cin, selection);

    string path = selection;

    ifstream file(path);

    if (!file.is_open()) {
        std::cerr << "Failed to open file at: " << path << '\n';
        return 1;
    }

    string filename = fs::path(path).filename().string();
    
    string budget = "LocalBudgets/Budgets/" + filename;
    ofstream write(budget);

    if (!write) {
        cerr << "Faied to open file.\n";
        return 1;
    }


    string line;
    while(getline(file, line)) {
        write << line << endl;
    }
    
    cout << "Imported" << endl;
    return 0;
}

int exportBudget() {
    fs::path dir_path = "./LocalBudgets/Budgets";
    vector<fs::path> txt_files;

    try {
        for (const auto& entry : fs::directory_iterator(dir_path)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                txt_files.push_back(entry.path());
            }
        }
    } catch (const fs::filesystem_error& e) {
        cerr << "Filesystem error: " << e.what() << '\n';
    }

    // Print results
    for (const auto& file : txt_files) {
        cout << file.filename().string() << endl;
    }

    cout << "What file do you want to export: ";
    string selection;
    cin.ignore();
    getline(cin, selection);

    string budget = "LocalBudgets/Budgets/" + selection;
    ifstream file(budget);

    if (file.is_open()) {
        string dir_path;
        cout << "Please copy the path to the folder you would like to export to and paste it without quotes and a slash at the end." << endl << "Path: ";
        getline(cin, dir_path);
        dir_path += selection;
        
        ofstream write(dir_path);

        if (!write) {
            cerr << "Faied to open directory.\n";
            return 1;
        }

        string line;
        while(getline(file, line)) {
            write << line << endl;
        }
    } else {
        std::cout << "File does not exist.\n";
        return 1;
    }
    cout << "Exported" << endl;
    return 0;
}

int CreateBudget() {
    cout << "What should the budget name be (will fail if budget with that name exists): ";
    string selection;
    cin.ignore();
    getline(cin, selection);

    string budget = "LocalBudgets/Budgets/" + selection + ".txt";
    
    ifstream old_file(budget);

    if (!old_file.is_open()) {
        ofstream file(budget);

        if (!file) {
            cout << "failed to create file." << endl;
            return 1;
        }

        cout << "Budget Created" << endl;
    } else {
        cout << "Budget already exists" << endl;
        return 1;
    }
    return 0;
}