#pragma once
#include "filehandler.h"
#include "loanhandler.h"
#include <string>
using namespace std;

class ChatbotCore {
private:
    FileHandler fileHandler;

    // Helper function
    string toLower(string s);
    void handleLoan(const string& loanType, const string& filename);

public:
    void startChat(const string& filename);
};
