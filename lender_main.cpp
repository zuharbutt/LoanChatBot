// Remove-Item Lender.exe -ErrorAction Ignore
// g++ -std=c++17 `
//   lender_main.cpp `
//   applicationsstatus.cpp `
//   application_input.cpp `
//   ApplicationsSaver.cpp `
//   FileSaver.cpp `
//   FolderCreator.cpp `
//   ImagePathHelper.cpp `
//   IDGenerator.cpp `
//   loanhandler.cpp `
//   filehandler.cpp `
//   InstallmentPlan.cpp `
//   MonthUtils.cpp `
//   -o Lender.exe


// to run after upper wali command 
//.\Lender.exe

#include "applicationsstatus.h"
#include "application_model.h"
#include <iostream>
using namespace std;

int main()
{
    ApplicationRecord apps[500];
    int appCount = 0;

    loadApplications(apps, appCount);

    if (appCount == 0)
    {
        cout << "No applications found.\n";
    }

    int choice;

    do {
        cout << "\n===== LENDER MENU =====\n";
        cout << "1. View All Applications\n";
        cout << "2. View Application Details\n";
        cout << "3. Approve/Reject an Application\n";
        cout << "4. Save and Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: showAllApplications(apps, appCount); break;
        case 2: viewApplicationDetails(apps, appCount); break;
        case 3: approveReject(apps, appCount); break;
        case 4: saveApplications(apps, appCount); cout << "Saved.\n"; break;
        default: cout << "Invalid choice.\n";
        }

    } while (choice != 4);

    return 0;
}
