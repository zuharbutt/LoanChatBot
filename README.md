# 🏦 Loan Management System & Application Chatbot

A console-based C++ application containing a user-facing **Loan Application Chatbot** and a back-office **Lender Admin Portal** to streamline loan queries, applications, and approvals (screenshots attached at end) .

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

<img width="997" height="533" alt="lender1" src="https://github.com/user-attachments/assets/349a6f63-754e-4a75-9c33-65b5bcde121f" />


<img width="853" height="712" alt="lender2" src="https://github.com/user-attachments/assets/ef72e8d3-b291-40ff-8106-e1fd26c8c1d9" />

<img width="707" height="832" alt="lender3" src="https://github.com/user-attachments/assets/305e2caa-c395-45d4-8b47-4c551e252e43" />

<img width="582" height="250" alt="LENDER4" src="https://github.com/user-attachments/assets/697dd3a6-f567-4ca8-89e0-6d5f02fb8925" />




<img width="432" height="287" alt="c1" src="https://github.com/user-attachments/assets/d945c76f-a7a0-48c0-b190-a3bfa44031e2" />


<img width="721" height="485" alt="c2" src="https://github.com/user-attachments/assets/80e85337-e115-4501-9584-3e6155fb7b5d" />




https://github.com/user-attachments/assets/d44764a8-736c-4d73-ad37-db71163fc10e






