#include "IoUChat.h"
#include <fstream>
#include <sstream>
#include <set>
#include <algorithm>
#include <iostream>

// Color codes for terminal output
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

using namespace std;

// ------------------------------------------------------------
// Tokenize a string into lowercase words
// ------------------------------------------------------------
vector<string> tokenize(const string& s) {
    vector<string> tokens;
    string word;
    istringstream iss(s);

    while (iss >> word) {
        transform(word.begin(), word.end(), word.begin(), ::tolower);
        tokens.push_back(word);
    }
    return tokens;
}

// ------------------------------------------------------------
// Compute Intersection-over-Union between two token sets
// ------------------------------------------------------------
double computeIoU(const vector<string>& a, const vector<string>& b) {
    set<string> setA(a.begin(), a.end());
    set<string> setB(b.begin(), b.end());

    vector<string> intersection;
    vector<string> unionSet;

    set_intersection(
        setA.begin(), setA.end(),
        setB.begin(), setB.end(),
        back_inserter(intersection)
    );

    set_union(
        setA.begin(), setA.end(),
        setB.begin(), setB.end(),
        back_inserter(unionSet)
    );

    if (unionSet.empty()) 
        return 0.0;

    return (double)intersection.size() / unionSet.size();
}

// ------------------------------------------------------------
// Load Human 1 → Human 2 corpus from file
// ------------------------------------------------------------
bool IoUChat::loadCorpus(const string& filename) {
    ifstream file(filename);
    if (!file.is_open())
        return false;

    string line, lastHuman1;

    while (getline(file, line)) {
        if (line.substr(0, 7) == "Human 1") {
            lastHuman1 = line.substr(9);   // Skip: "Human 1: "
        }
        else if (line.substr(0, 7) == "Human 2") {
            corpus.push_back({ lastHuman1, line.substr(9) });
        }
    }

    file.close();
    return true;
}

// ------------------------------------------------------------
// Get chatbot response based on highest IoU match
// ------------------------------------------------------------
string IoUChat::getResponse(const string& userInput) {
    vector<string> userTokens = tokenize(userInput);

    double maxIoU = 0.0;
    int bestIndex = -1;

    for (int i = 0; i < (int)corpus.size(); ++i) {
        vector<string> human1Tokens = tokenize(corpus[i].human1);

        double iou = computeIoU(userTokens, human1Tokens);

        if (iou > maxIoU) {
            maxIoU = iou;
            bestIndex = i;
        }
    }

    if (bestIndex == -1 || maxIoU == 0)
        return "Sorry, I didn't understand that.";

    return corpus[bestIndex].human2;
}
