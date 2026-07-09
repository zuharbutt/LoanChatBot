// applications.cpp

#include "applicationsstatus.h"
#include "application_model.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

// Load data from applications.txt
void loadApplications(ApplicationRecord apps[], int& count)
{
    ifstream fin("applications.txt");
    count = 0;
    if (!fin.is_open()) {
        cout << "Error: applications.txt not found.\n";
        return;
    }

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        apps[count].rawLine = line;

        stringstream ss(line);
        string field;
        int index = 0;
        string lastField;

        // Parse fields into a vector first
        vector<string> fields;
        while (getline(ss, field, '#')) {
            fields.push_back(field);
        }
        
        if (fields.empty()) continue;
        
        // Application ID is always first
        apps[count].id = fields[0];
        
        // Detect if second field is a checkpoint status
        bool hasCheckpoint = false;
        if (fields.size() > 1) {
            string secondField = fields[1];
            if (secondField == "C1" || secondField == "C2" || secondField == "C3" || secondField == "NONE") {
                hasCheckpoint = true;
            }
        }
        
        // Field positions depend on format:
        // With checkpoint: appId#checkpoint#skipFlag#name#father#address#contact#cnic#...
        // Without checkpoint: appId#name#father#address#contact#email#cnic#...
        int nameIndex = hasCheckpoint ? 3 : 1;
        int cnicIndex = hasCheckpoint ? 7 : 6;
        
        if ((int)fields.size() > nameIndex) {
            apps[count].name = fields[nameIndex];
        }
        
        if ((int)fields.size() > cnicIndex) {
            apps[count].cnic = fields[cnicIndex];
        }
        
        // Status handling:
        // For checkpoint records: last field is timestamp, second-to-last is empty or status
        // For complete records: last field is status (PENDING/APPROVED/REJECTED)
        if (!fields.empty()) {
            string lastField = fields.back();
            // Check if last field is a timestamp (contains 'T' and 'Z')
            if (lastField.find('T') != string::npos && lastField.find('Z') != string::npos) {
                // This is a checkpoint record with timestamp
                if (hasCheckpoint) {
                    apps[count].status = "CHECKPOINT-" + fields[1]; // Show C1, C2, or C3
                } else {
                    apps[count].status = "INCOMPLETE";
                }
            } else {
                // This is a regular status
                apps[count].status = lastField.empty() ? "PENDING" : lastField;
            }
        }

        count++;
    }

    fin.close();
}


// Save updated applications back to file
void saveApplications(ApplicationRecord apps[], int count) 
{
    ofstream fout("applications.txt");

    for (int i = 0; i < count; i++)
    {
        fout << apps[i].rawLine << "\n";
    }

    fout.close();
}

// Show ID + Name + CNIC + Status
void showAllApplications(ApplicationRecord apps[], int count)
{
    cout << "\n=== ALL APPLICATIONS ===\n";
    cout << std::left << std::setw(8) << "ID" 
         << std::setw(25) << "Name" 
         << std::setw(16) << "CNIC" 
         << std::setw(12) << "Status" << "\n";
    cout << string(61, '-') << "\n";

    for (int i = 0; i < count; i++) 
    {
        cout << std::left << std::setw(8) << apps[i].id 
             << std::setw(25) << apps[i].name 
             << std::setw(16) << apps[i].cnic 
             << std::setw(12) << apps[i].status << "\n";
    }
}

// Print formatted application details with headings
void viewApplicationDetails(ApplicationRecord apps[], int count) 
{
    string id;
    cout << "Enter Application ID to view: ";
    cin >> id;

    for (int i = 0; i < count; i++) 
    {
        if (apps[i].id == id)
        {
            // Parse the fields
            vector<string> fields;
            stringstream ss(apps[i].rawLine);
            string field;
            while (getline(ss, field, '#')) {
                fields.push_back(field);
            }
            
            // Detect format
            bool hasCheckpoint = false;
            if (fields.size() > 1 && (fields[1] == "C1" || fields[1] == "C2" || fields[1] == "C3" || fields[1] == "NONE")) {
                hasCheckpoint = true;
            }
            
            int offset = hasCheckpoint ? 1 : 0;
            
            cout << "\n" << string(62, '=') << "\n";
            cout << "         APPLICATION DETAILS - ID: " << fields[0] << "\n";
            cout << string(62, '=') << "\n\n";
            
            if (hasCheckpoint) {
                cout << "Checkpoint Status    : " << fields[1] << " (Incomplete Application)\n\n";
            }
            
            cout << "--- PERSONAL INFORMATION ---\n";
            if ((int)fields.size() > 1 + offset && !fields[1 + offset].empty() && fields[1 + offset] != "no") cout << "Full Name            : " << fields[1 + offset] << "\n";
            if ((int)fields.size() > 2 + offset && !fields[2 + offset].empty()) cout << "Father's Name        : " << fields[2 + offset] << "\n";
            if ((int)fields.size() > 3 + offset && !fields[3 + offset].empty()) cout << "Postal Address       : " << fields[3 + offset] << "\n";
            if ((int)fields.size() > 4 + offset && !fields[4 + offset].empty()) cout << "Contact Number       : " << fields[4 + offset] << "\n";
            if ((int)fields.size() > 5 + offset && !fields[5 + offset].empty()) cout << "Email                : " << fields[5 + offset] << "\n";
            if ((int)fields.size() > 6 + offset && !fields[6 + offset].empty()) cout << "CNIC                 : " << fields[6 + offset] << "\n";
            if ((int)fields.size() > 7 + offset && !fields[7 + offset].empty()) cout << "CNIC Expiry          : " << fields[7 + offset] << "\n";
            if ((int)fields.size() > 8 + offset && !fields[8 + offset].empty()) cout << "Employment Status    : " << fields[8 + offset] << "\n";
            if ((int)fields.size() > 9 + offset && !fields[9 + offset].empty()) cout << "Marital Status       : " << fields[9 + offset] << "\n";
            if ((int)fields.size() > 10 + offset && !fields[10 + offset].empty()) cout << "Gender               : " << fields[10 + offset] << "\n";
            if ((int)fields.size() > 11 + offset && !fields[11 + offset].empty()) cout << "Dependents           : " << fields[11 + offset] << "\n";
            
            cout << "\n--- FINANCIAL INFORMATION ---\n";
            if ((int)fields.size() > 12 + offset && !fields[12 + offset].empty()) cout << "Annual Income (PKR)  : " << fields[12 + offset] << "\n";
            if ((int)fields.size() > 13 + offset && !fields[13 + offset].empty()) cout << "Avg Electric Bill    : " << fields[13 + offset] << "\n";
            if ((int)fields.size() > 14 + offset && !fields[14 + offset].empty()) cout << "Current Bill         : " << fields[14 + offset] << "\n";
            if ((int)fields.size() > 15 + offset) {
                string loanData = fields[15 + offset];
                if (loanData.find('|') != string::npos) {
                    // New format with pipe separator
                    cout << "Previous Loans       : " << loanData << "\n";
                } else {
                    // Old format - individual fields
                    cout << "Has Previous Loan    : " << loanData << "\n";
                    if ((int)fields.size() > 16 + offset) cout << "  Total Amount       : " << fields[16 + offset] << "\n";
                    if ((int)fields.size() > 17 + offset) cout << "  Amount Returned    : " << fields[17 + offset] << "\n";
                    if ((int)fields.size() > 18 + offset) cout << "  Amount Due         : " << fields[18 + offset] << "\n";
                    if ((int)fields.size() > 19 + offset) cout << "  Bank Name          : " << fields[19 + offset] << "\n";
                    if ((int)fields.size() > 20 + offset) cout << "  Loan Category      : " << fields[20 + offset] << "\n";
                }
            }
            
            // Reference index depends on loan format
            int refStartIndex = 15 + offset;
            if ((int)fields.size() > 15 + offset && fields[15 + offset].find('|') == string::npos) {
                refStartIndex = 21 + offset; // Old format with 6 loan fields
            } else {
                refStartIndex = 16 + offset; // New format with 1 loan field
            }
            
            cout << "\n--- REFERENCES ---\n";
            bool hasRef1 = (int)fields.size() > refStartIndex && !fields[refStartIndex].empty() && fields[refStartIndex].find('|') == string::npos;
            bool hasRef2 = (int)fields.size() > refStartIndex + 5 && !fields[refStartIndex + 5].empty() && fields[refStartIndex + 5].find('|') == string::npos;
            
            if (!hasRef1 && !hasRef2) {
                cout << "(No references provided yet)\n";
            } else {
                if (hasRef1) {
                    if ((int)fields.size() > refStartIndex) cout << "Reference 1 Name     : " << fields[refStartIndex] << "\n";
                    if ((int)fields.size() > refStartIndex + 1 && !fields[refStartIndex + 1].empty()) cout << "Reference 1 CNIC     : " << fields[refStartIndex + 1] << "\n";
                    if ((int)fields.size() > refStartIndex + 2 && !fields[refStartIndex + 2].empty()) cout << "Reference 1 Issue    : " << fields[refStartIndex + 2] << "\n";
                    if ((int)fields.size() > refStartIndex + 3 && !fields[refStartIndex + 3].empty()) cout << "Reference 1 Phone    : " << fields[refStartIndex + 3] << "\n";
                    if ((int)fields.size() > refStartIndex + 4 && !fields[refStartIndex + 4].empty()) cout << "Reference 1 Email    : " << fields[refStartIndex + 4] << "\n";
                    cout << "\n";
                }
                
                if (hasRef2) {
                    if ((int)fields.size() > refStartIndex + 5) cout << "Reference 2 Name     : " << fields[refStartIndex + 5] << "\n";
                    if ((int)fields.size() > refStartIndex + 6 && !fields[refStartIndex + 6].empty()) cout << "Reference 2 CNIC     : " << fields[refStartIndex + 6] << "\n";
                    if ((int)fields.size() > refStartIndex + 7 && !fields[refStartIndex + 7].empty()) cout << "Reference 2 Issue    : " << fields[refStartIndex + 7] << "\n";
                    if ((int)fields.size() > refStartIndex + 8 && !fields[refStartIndex + 8].empty()) cout << "Reference 2 Phone    : " << fields[refStartIndex + 8] << "\n";
                    if ((int)fields.size() > refStartIndex + 9 && !fields[refStartIndex + 9].empty()) cout << "Reference 2 Email    : " << fields[refStartIndex + 9] << "\n";
                }
            }
            
            cout << "\n--- DOCUMENTS ---\n";
            bool hasDocuments = false;
            if ((int)fields.size() > refStartIndex + 10 && !fields[refStartIndex + 10].empty()) {
                cout << "CNIC Front Path      : " << fields[refStartIndex + 10] << "\n";
                hasDocuments = true;
            }
            if ((int)fields.size() > refStartIndex + 11 && !fields[refStartIndex + 11].empty()) {
                cout << "CNIC Back Path       : " << fields[refStartIndex + 11] << "\n";
                hasDocuments = true;
            }
            if ((int)fields.size() > refStartIndex + 12 && !fields[refStartIndex + 12].empty()) {
                cout << "Bill Path            : " << fields[refStartIndex + 12] << "\n";
                hasDocuments = true;
            }
            if ((int)fields.size() > refStartIndex + 13 && !fields[refStartIndex + 13].empty()) {
                cout << "Salary/Statement     : " << fields[refStartIndex + 13] << "\n";
                hasDocuments = true;
            }
            if (!hasDocuments) {
                cout << "(No documents uploaded yet)\n";
            }
            
            cout << "\n--- STATUS ---\n";
            cout << "Application Status   : " << apps[i].status << "\n";
            cout << "\n" << string(62, '=') << "\n";
            
            return;
        }
    }
    cout << "Application not found.\n";
}

// Approve or Reject application
void approveReject(ApplicationRecord apps[], int count) 
{
    string id;
    cout << "Enter Application ID to update (approve/reject): ";
    cin >> id;

    for (int i = 0; i < count; i++) 
    {
        if (apps[i].id == id)
        {

            cout << "Current Status: " << apps[i].status << "\n";
            cout << "Enter new status (APPROVED/REJECTED): ";
            string newStatus;
            cin >> newStatus;

            // Replace in rawLine
            int pos = apps[i].rawLine.rfind('#');
            apps[i].rawLine = apps[i].rawLine.substr(0, pos + 1) + newStatus;
            apps[i].status = newStatus;

            cout << "Status updated.\n";
            return;
        }
    }
    cout << "Application ID not found.\n";
}
