# 🏦 Loan Management System & Application Chatbot

A console-based C++ application containing a user-facing **Loan Application Chatbot** and a back-office **Lender Admin Portal** to streamline loan queries, applications, and approvals.

---

## 🛠️ Technologies Used
- **Language:** C++ (C++17 standard)
- **Compiler:** `g++` (GCC)
- **Data Storage:** Flat-file database (`applications.txt` and text-based configuration files like `Home.txt`, `CarLoan.txt`, `BikeLoan.txt`)
- **State Management:** Checkpoint-based saving mechanism to local files.

---

## 🌟 Key Features

### 1. Loan Application Chatbot
- **Interactive Querying:** Chat with the bot to view available categories (Home, Car, Bike loans), monthly installment schedules, interest rates, and loan terms.
- **Robust Validation:** Validates format for CNIC (13 digits), dates (`DD-MM-YYYY`), email addresses, and phone numbers.
- **Case-Insensitive Inputs:** Gracefully handles user inputs in any case (e.g., `salaried`, `SALARIED`, `Salaried`).
- **State Recovery (Checkpoints):** 
  - **C1 Checkpoint:** Saved after entering personal information.
  - **C2 Checkpoint:** Saved after entering financial details.
  - **C3 Checkpoint:** Saved after entering references and image attachments.
  - Allows users to pause and resume their application anytime using their CNIC.

### 2. Lender Admin Portal
- **View Applications:** List all submitted loan applications along with their current status (`PENDING`, `APPROVED`, `REJECTED`).
- **Detailed Inspection:** View comprehensive borrower details including personal profiles, income, previous loans, and reference contacts.
- **Decision Management:** Change application status (Approve/Reject) and persist the decision back to the main database.

---

## 🚀 How to Run the Applications

### 1. Compilation
Make sure you have `g++` installed and added to your system environment variables. Run the compilation commands below in your terminal.

#### Compile the Chatbot:
```powershell
g++ -std=c++17 Chatbot.cpp Chatbotfunctionality.cpp application_input.cpp ApplicationsSaver.cpp FileSaver.cpp FolderCreator.cpp ImagePathHelper.cpp IDGenerator.cpp loanhandler.cpp filehandler.cpp InstallmentPlan.cpp -o chatbot.exe
```

#### Compile the Lender Portal:
```powershell
g++ -std=c++17 lender_main.cpp applicationsstatus.cpp application_input.cpp ApplicationsSaver.cpp FileSaver.cpp FolderCreator.cpp ImagePathHelper.cpp IDGenerator.cpp loanhandler.cpp filehandler.cpp InstallmentPlan.cpp MonthUtils.cpp -o Lender.exe
```

---

### 2. Execution

#### Start the Chatbot:
```powershell
./chatbot.exe
```

#### Start the Lender Portal:
```powershell
./Lender.exe
```

---

## 📂 Project Structure
- `Chatbot.cpp` / `Chatbotfunctionality.cpp` — Main chatbot entry point and core logic.
- `lender_main.cpp` / `applicationsstatus.cpp` — Back-office lender menu and approval flow.
- `application_input.cpp` — Handles user profile inputs, validation, and multi-checkpoint saving.
- `loanhandler.cpp` — Manages reading/rendering loan options and installment calculations.
- `applications.txt` — Central flat-file database storing all application records.
- `*.txt` (e.g., `Home.txt`, `CarLoan.txt`, `BikeLoan.txt`) — Configured loan products and terms.
