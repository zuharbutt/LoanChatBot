#include "CheckpointManager.h"
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

string checkpointStatusToString(CheckpointStatus s) {
    switch(s) {
        case CheckpointStatus::C1: return "C1";
        case CheckpointStatus::C2: return "C2";
        case CheckpointStatus::C3: return "C3";
        case CheckpointStatus::COMPLETE: return "COMPLETE";
        default: return "NONE";
    }
}

CheckpointStatus stringToCheckpointStatus(const string &s) {
    if (s == "C1") return CheckpointStatus::C1;
    if (s == "C2") return CheckpointStatus::C2;
    if (s == "C3") return CheckpointStatus::C3;
    if (s == "COMPLETE") return CheckpointStatus::COMPLETE;
    return CheckpointStatus::NONE;
}

// Helper: parse a row from applications.txt
// Format: appId#status#fullName#fatherName#postalAddress#contactNumber#email#cnic#cnicExpiry#employmentStatus#maritalStatus#gender#dependents#annualIncome#avgElectricityBill#currentElectricityBill#loanInfo#ref1#ref2#cnicFrontPath#cnicBackPath#billPath#salaryPath#timestamp
static bool parseApplicationRow(const string &line, string &outAppId, string &outStatus, Application &app) {
    if (line.empty()) return false;
    vector<string> fields;
    stringstream ss(line);
    string field;
    while (getline(ss, field, '#')) {
        fields.push_back(field);
    }
    if (fields.size() < 24) return false; // need at least appId + status + 22 fields
    outAppId = fields[0];
    outStatus = fields[1];
    app.fullName = fields[2];
    app.fatherName = fields[3];
    app.postalAddress = fields[4];
    app.contactNumber = fields[5];
    app.email = fields[6];
    app.cnic = fields[7];
    app.cnicExpiry = fields[8];
    app.employmentStatus = fields[9];
    app.maritalStatus = fields[10];
    app.gender = fields[11];
    try {
        app.dependents = (fields[12].empty() ? 0 : stoi(fields[12]));
    } catch (...) {
        app.dependents = 0;
    }
    app.annualIncome = fields[13];
    app.avgElectricityBill = fields[14];
    app.currentElectricityBill = fields[15];

    // Parse previousLoans: count|active,total,returned,due,bank,category|active,total,returned,due,bank,category|...
    string loansStr = fields[16];
    app.previousLoans.clear();
    vector<string> loanParts;
    stringstream lss(loansStr);
    string lp;
    while (getline(lss, lp, '|')) loanParts.push_back(lp);
    
    if (!loanParts.empty() && !loanParts[0].empty()) {
        int loanCount = 0;
        try {
            loanCount = stoi(loanParts[0]);
        } catch (...) {
            loanCount = 0;
        }
        for (int i = 1; i <= loanCount && i < (int)loanParts.size(); i++) {
            // Parse each loan: active,total,returned,due,bank,category
            vector<string> loanFields;
            stringstream lfs(loanParts[i]);
            string lf;
            while (getline(lfs, lf, ',')) loanFields.push_back(lf);
            
            if (loanFields.size() >= 6) {
                LoanInfo loan;
                loan.active = (loanFields[0] == "1");
                loan.totalAmount = loanFields[1];
                loan.amountReturned = loanFields[2];
                loan.amountDue = loanFields[3];
                loan.bankName = loanFields[4];
                loan.category = loanFields[5];
                app.previousLoans.push_back(loan);
            }
        }
    }

    // Desired loan type (field 17)
    app.desiredLoanType = (fields.size() > 17 ? fields[17] : "");

    // Parse ref1: name|cnic|issueDate|phone|email (field 18)
    string ref1Str = (fields.size() > 18 ? fields[18] : "");
    vector<string> ref1Parts;
    stringstream r1ss(ref1Str);
    string r1p;
    while (getline(r1ss, r1p, '|')) ref1Parts.push_back(r1p);
    if (ref1Parts.size() >= 5) {
        app.ref1.name = ref1Parts[0];
        app.ref1.cnic = ref1Parts[1];
        app.ref1.cnicIssueDate = ref1Parts[2];
        app.ref1.phone = ref1Parts[3];
        app.ref1.email = ref1Parts[4];
    }

    // Parse ref2 (field 19)
    string ref2Str = (fields.size() > 19 ? fields[19] : "");
    vector<string> ref2Parts;
    stringstream r2ss(ref2Str);
    string r2p;
    while (getline(r2ss, r2p, '|')) ref2Parts.push_back(r2p);
    if (ref2Parts.size() >= 5) {
        app.ref2.name = ref2Parts[0];
        app.ref2.cnic = ref2Parts[1];
        app.ref2.cnicIssueDate = ref2Parts[2];
        app.ref2.phone = ref2Parts[3];
        app.ref2.email = ref2Parts[4];
    }

    app.cnicFrontPath = (fields.size() > 20 ? fields[20] : "");
    app.cnicBackPath = (fields.size() > 21 ? fields[21] : "");
    app.billPath = (fields.size() > 22 ? fields[22] : "");
    app.salaryPath = (fields.size() > 23 ? fields[23] : "");
    // fields[23] is timestamp (not used here)
    return true;
}

// Helper: serialize application to row
static string serializeApplicationRow(const Application &app, const string &appId, const string &status) {
    ostringstream row;
    row << appId << "#" << status << "#"
        << app.fullName << "#" << app.fatherName << "#" << app.postalAddress << "#"
        << app.contactNumber << "#" << app.email << "#" << app.cnic << "#" << app.cnicExpiry << "#"
        << app.employmentStatus << "#" << app.maritalStatus << "#" << app.gender << "#"
        << app.dependents << "#" << app.annualIncome << "#" << app.avgElectricityBill << "#"
        << app.currentElectricityBill << "#";
    
    // Serialize previousLoans: count|active,total,returned,due,bank,category|...
    row << app.previousLoans.size();
    for (const auto &loan : app.previousLoans) {
        row << "|" << (loan.active ? "1" : "0") << ","
            << loan.totalAmount << "," << loan.amountReturned << ","
            << loan.amountDue << "," << loan.bankName << "," << loan.category;
    }
    row << "#";
    
    // Desired loan type
    row << app.desiredLoanType << "#";
    
    row << app.ref1.name << "|" << app.ref1.cnic << "|" << app.ref1.cnicIssueDate << "|" << app.ref1.phone << "|" << app.ref1.email << "#"
        << app.ref2.name << "|" << app.ref2.cnic << "|" << app.ref2.cnicIssueDate << "|" << app.ref2.phone << "|" << app.ref2.email << "#"
        << app.cnicFrontPath << "#" << app.cnicBackPath << "#" << app.billPath << "#" << app.salaryPath << "#"
        << "2025-11-26T00:00:00Z"; // placeholder timestamp
    return row.str();
}

bool CheckpointManager::saveCheckpoint(const Application &app, const string &appId, CheckpointStatus status) {
    string statusStr = checkpointStatusToString(status);
    // Check if appId already exists in applications.txt
    ifstream infile("applications.txt");
    vector<string> lines;
    string line;
    bool found = false;
    while (getline(infile, line)) {
        string existingId, existingStatus;
        Application temp;
        if (parseApplicationRow(line, existingId, existingStatus, temp) && existingId == appId) {
            // Update this row
            lines.push_back(serializeApplicationRow(app, appId, statusStr));
            found = true;
        } else {
            lines.push_back(line);
        }
    }
    infile.close();

    if (!found) {
        // Append new checkpoint
        lines.push_back(serializeApplicationRow(app, appId, statusStr));
    }

    // Write back
    ofstream outfile("applications.txt");
    if (!outfile) return false;
    for (auto &l : lines) {
        outfile << l << "\n";
    }
    return true;
}

bool CheckpointManager::loadCheckpoint(const string &appId, const string &cnic, Application &app, CheckpointStatus &outStatus) {
    ifstream infile("applications.txt");
    string line;
    while (getline(infile, line)) {
        string existingId, statusStr;
        Application temp;
        if (parseApplicationRow(line, existingId, statusStr, temp) && existingId == appId) {
            // Verify CNIC matches
            if (temp.cnic == cnic) {
                app = temp;
                outStatus = stringToCheckpointStatus(statusStr);
                return true;
            } else {
                // CNIC mismatch
                return false;
            }
        }
    }
    return false;
}

vector<string> CheckpointManager::listCheckpointsByContact(const string &cnic) {
    vector<string> appIds;
    ifstream infile("applications.txt");
    string line;
    while (getline(infile, line)) {
        string existingId, statusStr;
        Application temp;
        if (parseApplicationRow(line, existingId, statusStr, temp) && temp.cnic == cnic) {
            // Only list checkpoints (not COMPLETE/PENDING/APPROVED/REJECTED)
            CheckpointStatus cs = stringToCheckpointStatus(statusStr);
            if (cs == CheckpointStatus::C1 || cs == CheckpointStatus::C2 || cs == CheckpointStatus::C3) {
                appIds.push_back(existingId);
            }
        }
    }
    return appIds;
}

bool CheckpointManager::appIdExists(const string &appId) {
    ifstream infile("applications.txt");
    string line;
    while (getline(infile, line)) {
        string existingId, statusStr;
        Application temp;
        if (parseApplicationRow(line, existingId, statusStr, temp) && existingId == appId) {
            return true;
        }
    }
    return false;
}
