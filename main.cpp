#include <iostream>
#include <limits>
#include "BudgetManager.h"

using namespace std;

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