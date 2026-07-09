// InstallmentPlan.cpp
#include "InstallmentPlan.h"
#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

static string formatMoney(double value) {
    ostringstream oss;
    oss << fixed << setprecision(2) << value;
    string s = oss.str();
    size_t dot = s.find('.');
    string intpart = (dot == string::npos) ? s : s.substr(0, dot);
    string frac    = (dot == string::npos) ? "" : s.substr(dot);
    string res;
    int count = 0;
    for (int i = (int)intpart.size() - 1; i >= 0; --i) {
        res.insert(res.begin(), intpart[i]);
        ++count;
        if (count == 3 && i != 0 && intpart[i - 1] != '-') {
            res.insert(res.begin(), ',');
            count = 0;
        }
    }
    res += frac;
    return string("$") + res;
}

void InstallmentPlan::generatePlan(const string& itemName,
                                   double principal,
                                   int months) {
    if (months <= 0) {
        cout << "Installment plan not available for this item.\n";
        return;
    }

    double monthly = principal / months;

    cout << "Monthly Installment schedule for "
         << itemName << " (" << months << " months):\n";
    cout << left << setw(6) << "Month" << " "
         << right << setw(15) << "Installment" << " "
         << setw(15) << "Paid" << " "
         << setw(15) << "Remaining" << "\n";
    cout << string(60, '-') << "\n";

    double cumulativePaid = 0.0;
    for (int m = 1; m <= months; ++m) {
        cumulativePaid += monthly;
        double remaining = principal - cumulativePaid;
        if (remaining < 0) remaining = 0;
        cout << left << setw(6) << m << " "
             << right << setw(15) << formatMoney(monthly) << " "
             << setw(15) << formatMoney(cumulativePaid) << " "
             << setw(15) << formatMoney(remaining) << "\n";
    }
}
