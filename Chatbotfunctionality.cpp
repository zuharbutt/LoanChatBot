#include "Chatbotfunctionality.h"

#include <iostream>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <cstdlib>
#include <limits>
#include <string>
#include "IoUChat.h"

#include "application_input.h"

using namespace std;

string ChatbotCore::toLower(string s) {
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] += 32;
        }
    }
    return s;
}

void ChatbotCore::handleLoan(const string& loanType, const string& filename) {
    LoanHandler loan;
    if (!loan.loadLoanData(filename)) {
        cout << "Failed to load " << loanType << " data.\n";
        return;
    }

    cout << "\n" << loanType << " Options:\n";
    loan.showItems();

    string choice;
    cout << "\nSelect an item: ";
    getline(cin, choice);

    int index = -1;

    // Check if choice is a number (for selection by index)
    try {
        int numChoice = stoi(choice);
        if (numChoice >= 1 && numChoice <= loan.getCount()) {
            index = numChoice - 1; // 0-based index
        }
    } catch (...) {
        // Not a number, try to match by name
        index = loan.getItemIndex(choice);
    }

    if (index != -1) {
        // Use the installment plan loaded from the file for this item
        int inst = loan.getInstallments(index);
        if (inst <= 0) {
            cout << "Installment plan not available for this item." << endl;
        } else {
            double monthly = loan.calculateMonthlyInstallment(index, inst);

            // Helper: format money with two decimals and thousands separators
            auto formatMoney = [](double value) {
                std::ostringstream oss;
                oss << std::fixed << std::setprecision(2) << value;
                std::string s = oss.str();
                size_t dot = s.find('.');
                std::string intpart =
                    (dot == std::string::npos) ? s : s.substr(0, dot);
                std::string frac =
                    (dot == std::string::npos) ? "" : s.substr(dot);
                std::string res;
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
            };

            double principal = loan.getPrincipal(index);

            cout << "Monthly Installment schedule for "
                 << loan.getItemName(index)
                 << " (" << inst << " months):\n";
            cout << left << setw(6) << "Month" << " "
                 << right << setw(15) << "Installment" << " "
                 << setw(15) << "Paid" << " "
                 << setw(15) << "Remaining" << "\n";
            cout << string(60, '-') << "\n";

            double cumulativePaid = 0.0;
            for (int m = 1; m <= inst; ++m) {
                cumulativePaid += monthly;
                double remaining = principal - cumulativePaid;
                if (remaining < 0) remaining = 0;
                cout << left << setw(6) << m << " "
                     << right << setw(15) << formatMoney(monthly) << " "
                     << setw(15) << formatMoney(cumulativePaid) << " "
                     << setw(15) << formatMoney(remaining) << "\n";
            }

            // After showing schedule, ask user whether to apply or return
            string applyChoice;
            cout << "\nPress 'q' to apply (or press Enter to return to main menu): ";
            getline(cin, applyChoice);

            if (!applyChoice.empty() && (toLower(applyChoice) == "q")) {
                cout << "\nThe application form will ask (in order):\n"
                     << " 1) Full Name\n"
                     << " 2) Father's Name\n"
                     << " 3) Postal Address\n"
                     << " 4) Contact number\n"
                     << " 5) Email address\n"
                     << " 6) CNIC number (13 digits without dashes)\n"
                     << " 7) CNIC expiry date (DD-MM-YYYY)\n"
                     << " 8) Employment status (Self-employed / salaried / retired / unemployed)\n"
                     << " 9) Marital status (Single / Married / Divorced / Widowed)\n"
                     << "10) Gender\n"
                     << "11) Number of dependents\n"
                     << "12) Annual income in PKR (digits only)\n"
                     << "13) Monthly average of last 12 electricity bills (PKR, digits only)\n"
                     << "14) Exact amount of current electricity bill (PKR, digits only)\n"
                     << "15) Existing loan information (if any)\n"
                     << "16) Details of two references\n"
                     << "17) Paths of CNIC front/back, bill, salary slip\n\n";

                cout << "After that you will see a summary and be asked to CONFIRM submission.\n";

                cout << flush;  // make sure everything above is on screen

                // Now start the form
                runApplicationInput();

                cout << "\nReturned from application form. Press Enter to continue.";
                getline(cin, applyChoice); // pause
            }
        }
    } else {
        cout << "Invalid selection.\n";
    }
}

void ChatbotCore::startChat(const string& loanFilename) {
    while (true) {
        cout << "\n========================================\n";
        cout << "       LOAN APPLICATION CHATBOT\n";
        cout << "========================================\n";
        cout << "Select Mode:\n";
        cout << "  G - General Chat\n";
        cout << "  C - Loan Chatbot\n";
        cout << "  X - Exit\n";
        cout << "Enter choice: ";
        
        string mode;
        getline(cin, mode);
        mode = toLower(mode);

        if (mode == "x" || mode == "exit") {
            cout << "Goodbye!\n";
            break;
        }

        if (mode == "g") {
            IoUChat generalChat;
            if (!generalChat.loadCorpus("human_chat_corpus.txt")) {
                cout << "Failed to load human_chat_corpus.txt\n";
                continue;
            }

            cout << "\n=== General Chat Mode ===\n";
            cout << "Type 'back' to return to main menu, 'exit' to quit.\n";
            while (true) {
                cout << "\nYou: ";
                string input;
                getline(cin, input);
                string lowerInput = toLower(input);
                if (lowerInput == "exit" || lowerInput == "x") {
                    cout << "Goodbye!\n";
                    return;
                }
                if (lowerInput == "back") break;
                cout << "Chatbot: " << generalChat.getResponse(input) << "\n";
            }

        } else if (mode == "c") {
            // Existing loan/chatbot mode
            if (!fileHandler.loadUtterances(loanFilename)) {
                cout << "Failed to load utterances.\n";
                continue;
            }

            cout << "\n=== Loan Chatbot Mode ===\n";
            cout << "Type 'back' to return to main menu, 'exit' to quit.\n";
            string userInput;
            while (true) {
                cout << "\nYou: ";
                getline(cin, userInput);
                string lowerInput = toLower(userInput);
                if (lowerInput == "exit" || lowerInput == "x") {
                    cout << "Goodbye!\n";
                    return;
                }
                if (lowerInput == "back") break;

                // Check for application trigger
                if (lowerInput == "a" || lowerInput == "apply") {
                    cout << "Chatbot: Starting loan application process...\n\n";
                    cout << "What type of loan would you like to apply for?\n";
                    cout << "1. Home Loan\n";
                    cout << "2. Car Loan\n";
                    cout << "3. Bike Loan\n";
                    cout << "Enter choice (1-3): ";
                    
                    string loanChoice;
                    getline(cin, loanChoice);
                    
                    string selectedLoanType = "";
                    if (loanChoice == "1") {
                        selectedLoanType = "Home";
                        cout << "\nYou selected: Home Loan\n";
                        handleLoan("Home Loan", "Home.txt");
                    } else if (loanChoice == "2") {
                        selectedLoanType = "Car";
                        cout << "\nYou selected: Car Loan\n";
                        handleLoan("Car Loan", "CarLoan.txt");
                    } else if (loanChoice == "3") {
                        selectedLoanType = "Bike";
                        cout << "\nYou selected: Bike Loan\n";
                        handleLoan("Bike Loan", "BikeLoan.txt");
                    } else {
                        cout << "Invalid choice. Returning to chat.\n";
                    }
                    continue;
                }

                // Check for loan type queries
                if (lowerInput.find("home") != string::npos && lowerInput.find("loan") != string::npos) {
                    handleLoan("Home Loan", "Home.txt");
                    continue;
                }
                if (lowerInput.find("car") != string::npos && lowerInput.find("loan") != string::npos) {
                    handleLoan("Car Loan", "CarLoan.txt");
                    continue;
                }
                if (lowerInput.find("bike") != string::npos && lowerInput.find("loan") != string::npos) {
                    handleLoan("Bike Loan", "BikeLoan.txt");
                    continue;
                }

                // Default response from utterances
                string response = fileHandler.getResponse(userInput);
                cout << "Chatbot: " << response << endl;
            }
        } else {
            cout << "Invalid choice. Please select G, C, or X.\n";
        }
    }
}




