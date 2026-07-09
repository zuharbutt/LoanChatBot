#pragma once

#include <string>
struct PersonalForm {
    std::string appID;
    std::string fullName;
    std::string fatherName;
    std::string cnic;
    std::string contact;
    std::string email;
    std::string gender;
};

// Run the interactive application input module. Returns 0 on success.
int runApplicationInput();