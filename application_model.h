#pragma once
#include <string>
#include <vector>
using namespace std;

struct LoanInfo {
    bool active = false;
    string totalAmount;
    string amountReturned;
    string amountDue;
    string bankName;
    string category; // Car, Home, Bike
};

struct Reference {
    string name;
    string cnic;
    string cnicIssueDate; // DD-MM-YYYY
    string phone;
    string email;
};

struct Application {
    // Personal Information (C1)
    string fullName;
    string fatherName;
    string postalAddress;
    string contactNumber;
    string email;
    string cnic;        // 13 digits without dashes
    string cnicExpiry;  // DD-MM-YYYY
    string employmentStatus; // Self-employed, salaried, retired, unemployed
    string maritalStatus;    // Single, Married, Divorced, Widowed
    string gender;
    int    dependents = 0;

    // Financial Information (C2)
    string annualIncome;        // numeric string
    string avgElectricityBill;  // numeric string
    string currentElectricityBill; // numeric string
    vector<LoanInfo> previousLoans; // Support multiple loans

    // References and Images (C3)
    Reference  ref1;
    Reference  ref2;

    string cnicFrontPath;
    string cnicBackPath;
    string billPath;
    string salaryPath;

    // Desired Loan Information
    string desiredLoanType; // Home, Car, Bike

    // For lender
    string status = "PENDING";
};
