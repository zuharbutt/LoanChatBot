// InstallmentPlan.h
#pragma once
#include <string>
using std::string;

class InstallmentPlan {
public:
    // Simple version: just uses month numbers 1..N
    void generatePlan(const string& itemName,
                      double principal,
                      int months);
};
