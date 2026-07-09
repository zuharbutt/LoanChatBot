#pragma once
#include <string>
#include <iostream>
#include <fstream>
using namespace std;

class LoanHandler {
private:
    static const int MAX_ITEMS = 50;
    string itemNames[MAX_ITEMS];
    string sizes[MAX_ITEMS];
    double prices[MAX_ITEMS];
    double downPayments[MAX_ITEMS];
    int installments[MAX_ITEMS];
    int count;

    void trim(string &s);
    string cleanNumber(string s);

public:
    LoanHandler();
    bool loadLoanData(const string& filename);
    void showItems();
    void showItemDetails(int index);
    double calculateMonthlyInstallment(int index, int selectedInstallments);
    int getInstallments(int index);
    double getPrincipal(int index);
    int getItemIndex(const string& name);
    int getCount() { return count; }
    string getItemName(int index) { return (index >= 0 && index < count) ? itemNames[index] : ""; }
};
