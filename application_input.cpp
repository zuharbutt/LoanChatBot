// application_input.cpp
// Adapted from chatbot_input.cpp, wrapped as runApplicationInput()

#include <iostream>
#include <string>
#include <regex>
#include <limits>
#include <vector>
#include <iomanip>
#include <filesystem>
#include <random>
#include <chrono>
#include <sstream>
#include <fstream>
#include "application_model.h"
#include "CheckpointManager.h"
#include "FileUtils.h"

using namespace std;

struct ApplicationStatusCounts {
    int submitted = 0;  // PENDING
    int approved  = 0;  // APPROVED
    int rejected  = 0;  // REJECTED
};


// ---------- VALIDATION HELPERS ----------
string promptLine(const string &prompt) {
    cout << prompt;
    cout << flush;          // ensure the prompt is visible
    string s;
    getline(cin, s);
    return s;
}


string promptNonEmpty(const string &prompt) {
    string s;
    do {
        s = promptLine(prompt);
        if (s.empty()) cout << "Input cannot be empty. Please try again.\n";
    } while (s.empty());
    return s;
}

bool matchRegex(const string &s, const string &pattern) {
    regex r(pattern);
    return regex_match(s, r);
}

string promptRegex(const string &prompt, const string &pattern, const string &errMsg) {
    string s;
    do {
        s = promptLine(prompt);
        if (!matchRegex(s, pattern)) cout << errMsg << "\n";
    } while (!matchRegex(s, pattern));
    return s;
}

int promptInt(const string &prompt, int minVal = INT_MIN, int maxVal = INT_MAX) {
    while (true) {
        string s = promptLine(prompt);
        try {
            int v = stoi(s);
            if (v < minVal || v > maxVal) throw out_of_range("range");
            return v;
        } catch (...) {
            cout << "Please enter a valid integer";
            if (minVal != INT_MIN) cout << " (min " << minVal << ")";
            if (maxVal != INT_MAX) cout << " (max " << maxVal << ")";
            cout << ".\n";
        }
    }
}

// Validate date DD-MM-YYYY with basic checks
bool isValidDateDDMMYYYY(const string &d) {
    if(!matchRegex(d, R"(^\d{2}-\d{2}-\d{4}$)")) return false;
    int dd = stoi(d.substr(0,2));
    int mm = stoi(d.substr(3,2));
    int yyyy = stoi(d.substr(6,4));
    if (mm < 1 || mm > 12) return false;
    int mdays = 31;
    if (mm==2) mdays = 28 + ((yyyy%4==0 && (yyyy%100!=0 || yyyy%400==0)) ? 1 : 0);
    else if (mm==4 || mm==6 || mm==9 || mm==11) mdays = 30;
    return dd >= 1 && dd <= mdays;
}

// ---------- PROMPT SUBROUTINES ----------

// Prompt for a single loan entry
LoanInfo promptSingleLoan(int loanNumber) {
    cout << "\n--- Previous Loan #" << loanNumber << " ---\n";
    LoanInfo loan;
    
    string activeAns;
    do {
        activeAns = promptLine("Is this loan currently Active? (yes/no): ");
        for (auto &c: activeAns) c = tolower(c);
        if (activeAns == "yes") {
            loan.active = true;
            break;
        } else if (activeAns == "no") {
            loan.active = false;
            break;
        } else {
            cout << "Please answer 'yes' or 'no'.\n";
        }
    } while (true);
    
    loan.totalAmount = promptRegex("Total Loan Amount (PKR, digits only, no commas): ", R"(^\d+$)", "Enter numeric digits only, no commas or letters.");
    loan.amountReturned = promptRegex("Amount Returned (PKR, digits only): ", R"(^\d+$)", "Enter numeric digits only.");
    loan.amountDue = promptRegex("Amount Still Pending/Due (PKR, digits only): ", R"(^\d+$)", "Enter numeric digits only.");
    loan.bankName = promptNonEmpty("Bank Name: ");
    loan.category = promptRegex(
        "Loan Category (Car/Home/Bike): ",
        R"(^(Car|Home|Bike)$)",
        "Enter Car, Home or Bike."
    );
    
    return loan;
}

// Prompt for multiple previous loans
void promptPreviousLoans(vector<LoanInfo> &loans) {
    loans.clear();
    
    string ans;
    do {
        ans = promptLine("\nHave you taken any loan previously? (yes/no): ");
        for (auto &c: ans) c = tolower(c);
        if (ans == "yes") {
            break;
        } else if (ans == "no") {
            cout << "No previous loans recorded.\n";
            return;
        } else {
            cout << "Please answer 'yes' or 'no'.\n";
        }
    } while (true);
    
    int loanCount = 1;
    while (true) {
        LoanInfo loan = promptSingleLoan(loanCount);
        loans.push_back(loan);
        loanCount++;
        
        string addMore;
        do {
            addMore = promptLine("\nAdd another previous loan? (yes/no): ");
            for (auto &c: addMore) c = tolower(c);
            if (addMore == "yes" || addMore == "no") break;
            cout << "Please answer 'yes' or 'no'.\n";
        } while (true);
        
        if (addMore == "no") break;
    }
    
    cout << "\nTotal previous loans recorded: " << loans.size() << "\n";
}

Reference promptReference(int index) {
    cout << "\n--- Reference " << index << " ---\n";
    Reference r;
    r.name = promptNonEmpty("Name: ");
    r.cnic = promptRegex("CNIC (13 digits, no dashes): ", R"(^\d{13}$)", "CNIC must be exactly 13 digits.");
    r.cnicIssueDate = promptRegex("CNIC Issue Date (DD-MM-YYYY): ", R"(^\d{2}-\d{2}-\d{4}$)", "Use DD-MM-YYYY format.");
    while (!isValidDateDDMMYYYY(r.cnicIssueDate)) {
        cout << "Invalid date (e.g., 31-02-2020). Try again.\n";
        r.cnicIssueDate = promptRegex("CNIC Issue Date (DD-MM-YYYY): ", R"(^\d{2}-\d{2}-\d{4}$)", "Use DD-MM-YYYY format.");
    }
    r.phone = promptRegex("Phone number (digits only, include country code if any): ", R"(^\d{7,15}$)", "Enter digits only (7-15 digits).");
    r.email = promptRegex("Email: ", R"(^[^\s@]+@[^\s@]+\.[^\s@]+$)", "Enter a valid email.");
    return r;
}

// Document path prompting with validation
string promptDocumentPath(const string &documentName) {
    const uintmax_t MAX_FILE_SIZE = 10 * 1024 * 1024; // 10MB limit
    string path;
    while (true) {
        path = promptNonEmpty(documentName + " file path (png/jpg/jpeg/pdf): ");
        
        // Check if file exists
        if (!FileUtils::fileExists(path)) {
            cout << "Error: File not found at '" << path << "'. Please check the path and try again.\n";
            continue;
        }
        
        // Check file extension
        if (!FileUtils::hasAllowedExtension(path)) {
            cout << "Error: Invalid file type. Only png, jpg, jpeg, and pdf files are allowed.\n";
            continue;
        }
        
        // Check file size
        uintmax_t size = FileUtils::fileSize(path);
        if (size == 0) {
            cout << "Error: File is empty or cannot be read.\n";
            continue;
        }
        if (size > MAX_FILE_SIZE) {
            cout << "Error: File size exceeds 10MB limit. Current size: " << (size / 1024 / 1024) << " MB.\n";
            continue;
        }
        
        // All validations passed
        return path;
    }
}

// ---------- SUMMARY DISPLAY ----------
void displaySummary(const Application &a) {
    cout << "\n========== APPLICATION SUMMARY ==========" << "\n";
    cout << "Full Name: " << a.fullName << "\n";
    cout << "Father's Name: " << a.fatherName << "\n";
    cout << "Address: " << a.postalAddress << "\n";
    cout << "Contact: " << a.contactNumber << "\n";
    cout << "Email: " << a.email << "\n";
    cout << "CNIC: " << a.cnic << "  Expiry: " << a.cnicExpiry << "\n";
    cout << "Employment: " << a.employmentStatus << "  Marital: " << a.maritalStatus << "  Gender: " << a.gender << "\n";
    cout << "Dependents: " << a.dependents << "\n";
    cout << "\n--- Desired Loan ---\n";
    cout << "Loan Type: " << a.desiredLoanType << " Loan\n";
    cout << "\n--- Financial Information ---\n";
    cout << "Annual Income (PKR): " << a.annualIncome << "\n";
    cout << "Avg Electricity Bill (12 months): " << a.avgElectricityBill << "\n";
    cout << "Current Electricity Bill: " << a.currentElectricityBill << "\n";
    cout << "\n--- Previous Loans (" << a.previousLoans.size() << " total) ---\n";
    if (a.previousLoans.empty()) {
        cout << "  No previous loans.\n";
    } else {
        for (size_t i = 0; i < a.previousLoans.size(); i++) {
            const auto &loan = a.previousLoans[i];
            cout << "  Loan #" << (i+1) << ": " << (loan.active ? "Active" : "Inactive")
                 << " | Total: " << loan.totalAmount << " | Returned: " << loan.amountReturned
                 << " | Due: " << loan.amountDue << " | Bank: " << loan.bankName
                 << " | Category: " << loan.category << "\n";
        }
    }
    cout << "--- Reference 1 ---\n";
    cout << "  Name: " << a.ref1.name << "  CNIC: " << a.ref1.cnic << " Issue: " << a.ref1.cnicIssueDate << " Phone: " << a.ref1.phone << " Email: " << a.ref1.email << "\n";
    cout << "--- Reference 2 ---\n";
    cout << "  Name: " << a.ref2.name << "  CNIC: " << a.ref2.cnic << " Issue: " << a.ref2.cnicIssueDate << " Phone: " << a.ref2.phone << " Email: " << a.ref2.email << "\n";
    cout << "CNIC Front Image Path (local): " << a.cnicFrontPath << "\n";
    cout << "CNIC Back Image Path (local): " << a.cnicBackPath << "\n";
    cout << "Electricity Bill Image Path: " << a.billPath << "\n";
    cout << "Salary/Bank Statement Path: " << a.salaryPath << "\n";
    cout << "Application Status (will be set by lender): " << a.status << "\n";
    cout << "=========================================\n";
}

// ---------- SAVE IMPLEMENTATION ----------
namespace fs = std::filesystem;

static string generateAppId() {
    // generate a unique 4-digit id (0000-9999) by random attempts
    std::mt19937_64 rng((uint64_t)std::chrono::high_resolution_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<int> dist(0, 9999);
    for (int attempt = 0; attempt < 10000; ++attempt) {
        int v = dist(rng);
        std::ostringstream oss; oss << std::setw(4) << std::setfill('0') << v;
        string id = oss.str();
        if (!fs::exists(fs::path("data") / id)) return id;
    }
    // fallback: timestamp-based
    auto now = std::chrono::system_clock::now();
    auto tt = std::chrono::system_clock::to_time_t(now);
    std::ostringstream oss; oss << (tt % 10000);
    string id = oss.str();
    while (id.size() < 4) id = "0" + id;
    return id;
}

static string copyImageToAppFolder(const string &srcPath, const string &appFolder) {
    try {
        if (srcPath.empty()) return string();
        fs::path src(srcPath);
        string filename = src.filename().string();
        fs::path dst = fs::path(appFolder) / filename;
        if (fs::exists(src)) {
            fs::copy_file(src, dst, fs::copy_options::overwrite_existing);
            return dst.string();
        } else {
            // If source doesn't exist, still return intended path inside app folder
            return dst.string();
        }
    } catch (...) {
        return string();
    }
}

bool saveApplication(const Application &a, const string &appId) {
    try {
        // ensure data folder
        fs::path dataDir("data");
        if (!fs::exists(dataDir)) fs::create_directory(dataDir);

        fs::path appFolder = dataDir / appId;
        if (!fs::exists(appFolder)) {
            fs::create_directory(appFolder);
        }

        // copy images into appFolder (if provided)
        string savedCnicFront = copyImageToAppFolder(a.cnicFrontPath, appFolder.string());
        string savedCnicBack = copyImageToAppFolder(a.cnicBackPath, appFolder.string());
        string savedBill = copyImageToAppFolder(a.billPath, appFolder.string());
        string savedSalary = copyImageToAppFolder(a.salaryPath, appFolder.string());

        // Append record to applications.txt (fields separated by #)
        // Inside saveApplication, after you have appId and saved image paths

ofstream out("applications.txt", ios::app);
if (!out) return false;

auto writeField = [&](const string &s){ out << s << "#"; };

// 0: Application ID
writeField(appId);

// 1–5: basic info
writeField(a.fullName);
writeField(a.fatherName);
writeField(a.postalAddress);
writeField(a.contactNumber);
writeField(a.email);

// 6–7: CNIC info
writeField(a.cnic);
writeField(a.cnicExpiry);

// 8–12: demographics
writeField(a.employmentStatus);
writeField(a.maritalStatus);
writeField(a.gender);
writeField(to_string(a.dependents));
writeField(a.annualIncome);

// 13–14: bills
writeField(a.avgElectricityBill);
writeField(a.currentElectricityBill);

// 15: previous loans (serialize as count followed by loan records separated by |)
// Format: count|active,total,returned,due,bank,category|active,total,returned,due,bank,category|...
ostringstream loansStream;
loansStream << a.previousLoans.size();
for (const auto &loan : a.previousLoans) {
    loansStream << "|" << (loan.active ? "1" : "0") << ","
                << loan.totalAmount << ","
                << loan.amountReturned << ","
                << loan.amountDue << ","
                << loan.bankName << ","
                << loan.category;
}
writeField(loansStream.str());

// 16: desired loan type
writeField(a.desiredLoanType);

// 17–26: references
writeField(a.ref1.name);
writeField(a.ref1.cnic);
writeField(a.ref1.cnicIssueDate);
writeField(a.ref1.phone);
writeField(a.ref1.email);

writeField(a.ref2.name);
writeField(a.ref2.cnic);
writeField(a.ref2.cnicIssueDate);
writeField(a.ref2.phone);
writeField(a.ref2.email);

// 27–30: image paths
writeField(savedCnicFront);
writeField(savedCnicBack);
writeField(savedBill);
writeField(savedSalary);

// 31: status (PENDING / APPROVED / REJECTED)
writeField(a.status);

// remove last '#' and add newline
out.seekp(-1, ios::cur);
out << "\n";
    } catch (const exception& e) {
        cout << "Error saving application: " << e.what() << endl;
        return false;
    }
    return true;
}

// ---------- RUNNER ----------
int runApplicationInput() {
    Application app;
    string appId;
    CheckpointStatus resumeStatus = CheckpointStatus::NONE;

    cout << "=== Loan Application Form ===\n\n";

    // Ask if user wants to resume an existing application
    string resumeChoice = promptLine("Do you want to resume an existing application? (yes/no): ");
    for (auto &c : resumeChoice) c = tolower(c);
    if (resumeChoice == "yes") {
        string resumeAppId = promptNonEmpty("Enter your Application ID: ");
        string resumeCnic = promptRegex("Enter your CNIC (13 digits): ", R"(^\d{13}$)", "CNIC must be exactly 13 digits.");
        if (CheckpointManager::loadCheckpoint(resumeAppId, resumeCnic, app, resumeStatus)) {
            appId = resumeAppId;
            cout << "Loaded application " << appId << " (checkpoint: " << checkpointStatusToString(resumeStatus) << ")\n";
            cout << "Resuming from saved state...\n\n";
        } else {
            cout << "Failed to load application. No matching application found or CNIC mismatch.\n";
            cout << "Starting new application.\n";
            appId.clear();
        }
    }

    // If not resumed, start new application
    if (appId.empty()) {
        appId = generateAppId();
        cout << "New application started. Your application ID is: " << appId << "\n\n";
        
        // Ask for desired loan type for new applications
        cout << "What type of loan are you applying for?\n";
        cout << "1. Home Loan\n";
        cout << "2. Car Loan\n";
        cout << "3. Bike Loan\n";
        int loanChoice = promptInt("Enter choice (1-3): ", 1, 3);
        switch(loanChoice) {
            case 1: app.desiredLoanType = "Home"; break;
            case 2: app.desiredLoanType = "Car"; break;
            case 3: app.desiredLoanType = "Bike"; break;
        }
        cout << "You selected: " << app.desiredLoanType << " Loan\n\n";
    }

    // Skip completed sections when resuming
    bool skipPersonal = (resumeStatus >= CheckpointStatus::C1);
    bool skipFinancial = (resumeStatus >= CheckpointStatus::C2);
    bool skipReferences = (resumeStatus >= CheckpointStatus::C3);

    // ========== PERSONAL INFORMATION SECTION ==========
    if (!skipPersonal) {
        cout << "\n========== PERSONAL INFORMATION ==========\n";
        app.fullName = promptNonEmpty("Full Name: ");
        app.fatherName = promptNonEmpty("Father's Name: ");
        app.postalAddress = promptNonEmpty("Postal Address: ");
        app.contactNumber = promptRegex("Contact number (digits only, 7-15 digits): ", R"(^\d{7,15}$)", "Enter digits only (7-15 digits).");
        app.email = promptRegex("Email address: ", R"(^[^\s@]+@[^\s@]+\.[^\s@]+$)", "Enter a valid email address.");
        app.cnic = promptRegex("CNIC (13 digits without dashes): ", R"(^\d{13}$)", "CNIC must be exactly 13 digits.");
        app.cnicExpiry = promptRegex("CNIC Expiry Date (DD-MM-YYYY): ", R"(^\d{2}-\d{2}-\d{4}$)", "Use DD-MM-YYYY format.");
        while (!isValidDateDDMMYYYY(app.cnicExpiry)) {
            cout << "Invalid date format or value. Try again.\n";
            app.cnicExpiry = promptRegex("CNIC Expiry Date (DD-MM-YYYY): ", R"(^\d{2}-\d{2}-\d{4}$)", "Use DD-MM-YYYY format.");
        }

        // Employment status - case insensitive
        string empInput = promptLine("Employment status (self-employed/salaried/retired/unemployed): ");
        for (auto &c : empInput) c = tolower(c);
        while (empInput != "self-employed" && empInput != "salaried" && empInput != "retired" && empInput != "unemployed") {
            cout << "Enter one of: self-employed, salaried, retired, unemployed (case insensitive).\n";
            empInput = promptLine("Employment status: ");
            for (auto &c : empInput) c = tolower(c);
        }
        app.employmentStatus = empInput;

        // Marital status - case insensitive
        string maritalInput = promptLine("Marital status (single/married/divorced/widowed): ");
        for (auto &c : maritalInput) c = tolower(c);
        while (maritalInput != "single" && maritalInput != "married" && maritalInput != "divorced" && maritalInput != "widowed") {
            cout << "Enter one of: single, married, divorced, widowed (case insensitive).\n";
            maritalInput = promptLine("Marital status: ");
            for (auto &c : maritalInput) c = tolower(c);
        }
        app.maritalStatus = maritalInput;

        // Gender - case insensitive
        string genderInput = promptLine("Gender (male/female/other): ");
        for (auto &c : genderInput) c = tolower(c);
        while (genderInput != "male" && genderInput != "female" && genderInput != "other") {
            cout << "Enter one of: male, female, other (case insensitive).\n";
            genderInput = promptLine("Gender: ");
            for (auto &c : genderInput) c = tolower(c);
        }
        app.gender = genderInput;
        app.dependents = promptInt("Number of dependents (0 or positive integer): ", 0, 100);

        // Save checkpoint C1 after personal info collected
        cout << "\n[Checkpoint C1] Personal information collected. Saving checkpoint...\n";
        if (CheckpointManager::saveCheckpoint(app, appId, CheckpointStatus::C1)) {
            cout << "[Checkpoint C1] Saved successfully. You can resume using Application ID: " << appId << "\n\n";
        } else {
            cout << "[Checkpoint C1] Warning: Failed to save checkpoint. Continuing...\n\n";
        }
    } else {
        cout << "\n[Skipping Personal Information - Already completed]\n";
        cout << "Loaded data: " << app.fullName << " (CNIC: " << app.cnic << ")\n\n";
    }

    // ========== FINANCIAL INFORMATION SECTION ==========
    if (!skipFinancial) {
        cout << "\n========== FINANCIAL INFORMATION ==========\n";
        cout << "Please provide financial details with strict numeric validation.\n";
        cout << "Important: Enter numbers only (no commas, no letters, no symbols).\n\n";
        
        app.annualIncome = promptRegex("Annual Income in PKR (digits only, no commas): ", R"(^\d+$)", "Enter numeric digits only. No commas or letters allowed.");
        app.avgElectricityBill = promptRegex("Average Monthly Electricity Bill (last 12 months, PKR, digits only): ", R"(^\d+$)", "Enter numeric digits only. No commas or letters allowed.");
        app.currentElectricityBill = promptRegex("Current Electricity Bill Amount (PKR, digits only): ", R"(^\d+$)", "Enter numeric digits only. No commas or letters allowed.");
        
        // Previous loans subsection
        cout << "\n--- Previous Loans Subsection ---\n";
        promptPreviousLoans(app.previousLoans);
        
        // Save checkpoint C2 after financial info collected
        cout << "\n[Checkpoint C2] Financial information collected. Saving checkpoint...\n";
        if (CheckpointManager::saveCheckpoint(app, appId, CheckpointStatus::C2)) {
            cout << "[Checkpoint C2] Saved successfully. Application ID: " << appId << "\n\n";
        } else {
            cout << "[Checkpoint C2] Warning: Failed to save checkpoint. Continuing...\n\n";
        }
    } else {
        cout << "\n[Skipping Financial Information - Already completed]\n";
        cout << "Loaded data: Income: " << app.annualIncome << " PKR, Previous Loans: " << app.previousLoans.size() << "\n\n";
    }

    // ========== REFERENCES & IMAGES SECTION ==========
    if (!skipReferences) {
        cout << "\n========== REFERENCES & IMAGES ==========\n";
        // References
        app.ref1 = promptReference(1);
        app.ref2 = promptReference(2);

        // Document uploads with validation
        cout << "\nDocument Upload Section\n";
        cout << "Please provide paths to the following documents (png/jpg/jpeg/pdf, max 10MB each):\n";
        app.cnicFrontPath = promptDocumentPath("CNIC Front");
        app.cnicBackPath = promptDocumentPath("CNIC Back");
        app.billPath = promptDocumentPath("Recent Electricity Bill");
        app.salaryPath = promptDocumentPath("Salary Slip / Bank Statement");
        
        // Save checkpoint C3 after references and documents collected
        cout << "\n[Checkpoint C3] References and documents collected. Saving checkpoint...\n";
        if (CheckpointManager::saveCheckpoint(app, appId, CheckpointStatus::C3)) {
            cout << "[Checkpoint C3] Saved successfully. Application ID: " << appId << "\n\n";
        } else {
            cout << "[Checkpoint C3] Warning: Failed to save checkpoint. Continuing...\n\n";
        }
    } else {
        cout << "\n[Skipping References & Images - Already completed]\n";
        cout << "Reference 1: " << app.ref1.name << ", Reference 2: " << app.ref2.name << "\n\n";
    }

    // Display summary and confirm
    displaySummary(app);
    string confirm;
    do {
        confirm = promptLine("Do you want to submit the application? (yes/no): ");
        for (auto &c : confirm) c = tolower(c);
        if (confirm == "yes") {
            bool ok = saveApplication(app, appId);
            if (ok) cout << "Submission: SUCCESS. Application saved to applications.txt.\n";
            else cout << "Submission: FAILED. Check write permissions and disk.\n";
            break;
        } else if (confirm == "no") {
            cout << "Application discarded.\n";
            break;
        } else {
            cout << "Please answer 'yes' or 'no'.\n";
        }
    } while (true);

    cout << "Module finished.\n";
    return 0;
}
