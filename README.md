# CS-2450-final-project
a budgeting aplication for class

How to run.
1. have the current working directory be the CS-2460-final-project folder.
2. in the bash terminal run "G++ -std=c++17 main.cpp BudgetManager.cpp LocalBudgets/Budget.cpp BudgetProgram/CategoryProgram/CategoryManager.cpp BudgetProgram/CategoryProgram/Category/Category.cpp BudgetProgram/TransactionProgram/TransactionManager.cpp BudgetProgram/TransactionProgram/Transaction/Transaction.cpp -static -o main" this should compile the c++ code to an executable
3. in the bash terminal run "./main" this should run the code.

How to test.
1. have the current working directory be the CS-2460-final-project folder.
2. make sure you have a folder called "files" in your C drive. THIS WILL REMOVE ANY FILES ic "C:/files/" CALLED "TestFile.txt", but no new files will be left once it is done running.
3. in the bash terminal run "G++ -std=c++17 Tester.cpp BudgetManager.cpp LocalBudgets/Budget.cpp BudgetProgram/CategoryProgram/CategoryManager.cpp BudgetProgram/CategoryProgram/Category/Category.cpp BudgetProgram/TransactionProgram/TransactionManager.cpp BudgetProgram/TransactionProgram/Transaction/Transaction.cpp -static -o main" this should compile the c++ code to an executable
4. in the bash terminal run "./main" this should run the code.