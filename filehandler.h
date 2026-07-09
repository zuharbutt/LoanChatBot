
#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
using namespace std;

class FileHandler {
private:
    static const int MAX_UTTERANCES = 100;
    string keys[MAX_UTTERANCES];
    string responses[MAX_UTTERANCES];
    int count;
    string defaultResponse;

    void trim(string &s);
    string toLower(string s);

public:
    FileHandler();
    bool loadUtterances(const string& filename);
    string getResponse(string input);
};

#endif
