#pragma once
// applications.h

#ifndef APPLICATIONS_H
#define APPLICATIONS_H

#include <string>
using namespace std;

struct ApplicationRecord 
{
    string rawLine;     // the full line from file
    string id;          // application ID (first field)
    string name;        // applicant name
    string cnic;        // CNIC field
    string status;      // PENDING / APPROVED / REJECTED
};

// Function declarations
void loadApplications(ApplicationRecord apps[], int& count);
void saveApplications(ApplicationRecord apps[], int count);
void showAllApplications(ApplicationRecord apps[], int count);
void viewApplicationDetails(ApplicationRecord apps[], int count);
void approveReject(ApplicationRecord apps[], int count);

#endif
