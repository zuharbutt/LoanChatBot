#include "filehandler.h"
#include <fstream>
#include <iostream>

FileHandler::FileHandler() {
    count = 0;
    defaultResponse = "I'm sorry, I didn’t understand that.";
}

bool FileHandler::loadUtterances(const string& filename) {
    ifstream fileIn(filename.c_str());
    if (!fileIn) {
        cout << "Error: Could not open file " << filename << endl;
        return false;
    }

    string line;
    while (getline(fileIn, line) && count < MAX_UTTERANCES) {
        int pos = line.find('#');
        if (pos != -1) {
            string key = line.substr(0, pos);
            string value = line.substr(pos + 1);

            trim(key);
            trim(value);

            if (key == "*")
                defaultResponse = value;
            else {
                keys[count] = toLower(key);
                responses[count] = value;
                count++;
            }
        }
    }
    fileIn.close();
    return true;
}

string FileHandler::getResponse(string input) {
    input = toLower(input);
    for (int i = 0; i < count; i++) {
        if (input == keys[i])
            return responses[i];
    }
    return defaultResponse;
}

void FileHandler::trim(string &s) {
    while (!s.empty() && (s[0] == ' ' || s[0] == '\t'))
        s.erase(0, 1);
    while (!s.empty() && (s[s.size() - 1] == ' ' || s[s.size() - 1] == '\t'))
        s.erase(s.size() - 1);
}

string FileHandler::toLower(string s) {
    for (int i = 0; i < s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] = s[i] + 32;
    }
    return s;
}