#include "loanhandler.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <string>

using namespace std;
LoanHandler::LoanHandler() { count = 0; }

void LoanHandler::trim(string &s) {
    while (!s.empty() && (s[0] == ' ' || s[0] == '\t')) s.erase(0, 1);
    while (!s.empty() && (s[s.size() - 1] == ' ' || s[s.size() - 1] == '\t')) s.erase(s.size() - 1);
}

string LoanHandler::cleanNumber(string s) {
    string result;
    for (char c : s) {
        if (c != ',') result += c;
    }
    return result;
}

bool LoanHandler::loadLoanData(const string& filename) {
    ifstream file(filename.c_str());
    if (!file) {
        cout << "Error: Could not open file " << filename << endl;
        return false;
    }

    string line;
    getline(file, line); // Skip header

    while (getline(file, line) && count < MAX_ITEMS) {
        if (line.empty()) continue;

        // Split by '#'
        vector<string> f;
        string part;
        stringstream ss(line);
        while (getline(ss, part, '#')) {
            trim(part);
            f.push_back(part);
        }

        if (f.size() == 5) {
            // Home / Scooter style:
            // [0] Area/Category, [1] Size/Description,
            // [2] Installments, [3] Price, [4] Down Payment
            string area     = f[0];
            string size     = f[1];
            string instStr  = f[2];
            string priceStr = f[3];
            string downStr  = f[4];

            itemNames[count]    = area + " - " + size;
            sizes[count]        = size;
            installments[count] = atoi(instStr.c_str());
            prices[count]       = atof(cleanNumber(priceStr).c_str());
            downPayments[count] = atof(cleanNumber(downStr).c_str());
            count++;
        }
        else if (f.size() == 8) {
            // CarLoan style:
            // [0] Make, [1] Model, [2] Engine, [3] Used,
            // [4] Year, [5] Installments, [6] Price, [7] Down Payment
            string make     = f[0];
            string model    = f[1];
            string engine   = f[2];
            string used     = f[3];
            string year     = f[4];
            string instStr  = f[5];
            string priceStr = f[6];
            string downStr  = f[7];

            string name = make + " " + model + " " + engine +
                          "cc (" + used + ", " + year + ")";

            itemNames[count]    = name;
            sizes[count]        = model; // or engine, as you prefer
            installments[count] = atoi(instStr.c_str());
            prices[count]       = atof(cleanNumber(priceStr).c_str());
            downPayments[count] = atof(cleanNumber(downStr).c_str());
            count++;
        }
        else {
            // Unexpected format; skip this line safely
            continue;
        }
    }

    file.close();
    return true;
}


void LoanHandler::showItems() {
    cout << "\nAvailable Loan Items:\n";
    for (int i = 0; i < count; i++) cout << i + 1 << ". " << itemNames[i] << endl;
}


void LoanHandler::showItemDetails(int index) {
    if (index < 0 || index >= count) {
        cout << "Invalid item index." << endl;
        return;
    }
    cout << "\nItem Details:\n";
    cout << "Name: " << itemNames[index] << endl;
    cout << "Size: " << sizes[index] << endl;
    cout << "Price: " << prices[index] << endl;
    cout << "Down Payment: " << downPayments[index] << endl;
    cout << "Installments: " << installments[index] << endl;
}

int LoanHandler::getInstallments(int index) {
    if (index < 0 || index >= count) return 0;
    return installments[index];
}

double LoanHandler::getPrincipal(int index) {
    if (index < 0 || index >= count) return 0.0;
    return prices[index] - downPayments[index];
}



double LoanHandler::calculateMonthlyInstallment(int index, int selectedInstallments) {
    if (index < 0 || index >= count || selectedInstallments <= 0) return 0;
    return (prices[index] - downPayments[index]) / selectedInstallments;
}

int LoanHandler::getItemIndex(const string& name) {
    string lowerName = name;
    for (int i = 0; i < lowerName.size(); i++) if (lowerName[i] >= 'A' && lowerName[i] <= 'Z') lowerName[i] += 32;

    for (int i = 0; i < count; i++) {
        string temp = itemNames[i];
        for (int j = 0; j < temp.size(); j++) if (temp[j] >= 'A' && temp[j] <= 'Z') temp[j] += 32;
        if (temp == lowerName) return i;
    }
    return -1;
}
