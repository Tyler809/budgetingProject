#ifndef CATEGORYMANAGER_H
#define CATEGORYMANAGER_H

#include <string>
#include <vector>
#include "Category/Category.h"

using namespace std;

class CategoryManager {
    protected:
    vector<Category*> Accounts;
    vector<Category*> Categories;
    public:
    CategoryManager(string path);
    int AddCategory();
    int DeleteCategory();
    int BalanceCategories();
    int clearCategories();
    vector<Category*> getAccounts();
    vector<Category*> getCategories();
    int UpdateCategories(double amount);
};

#endif