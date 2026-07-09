// Remove-Item Chatbot.exe -ErrorAction Ignore
// g++ -std=c++17 `
//   Chatbot.cpp `
//   Chatbotfunctionality.cpp `
//   application_input.cpp `
//   ApplicationsSaver.cpp `
//   FileSaver.cpp `
//   FolderCreator.cpp `
//   ImagePathHelper.cpp `
//   IDGenerator.cpp `
//   loanhandler.cpp `
//   filehandler.cpp `
//   InstallmentPlan.cpp `
//   -o Chatbot.exe

// sfter thta run ye command 
//.\Chatbot.exe


//neeechay wli is for my laptop only



//Set-Location 'E:\Ise Project chatbot'; .\Chatbot.exe
#include "Chatbotfunctionality.h"
#include "application_input.h"

int main() {
    ChatbotCore chatbot;
    LoanHandler loanHandler;
    chatbot.startChat("Utterances.txt");
    return 0;
}
