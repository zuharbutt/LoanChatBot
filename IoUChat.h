#pragma once
#include <string>
#include <vector>
using namespace std;

struct GeneralChatEntry {
    string human1;
    string human2;
};

class IoUChat {
private:
    vector<GeneralChatEntry> corpus;
public:
    bool loadCorpus(const string& filename);   // Load human_chat_corpus.txt
    string getResponse(const string& userInput);  // Compute IoU and return response
};
