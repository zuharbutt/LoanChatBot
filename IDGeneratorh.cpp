#include "IDGenerator.h"
#include <fstream>
#include <string>
using namespace std;

string IDGenerator::generateID(const string& fileName)
{
    ifstream fin(fileName.c_str());
    int count = 0;

    if (fin.is_open())
    {
        string line;
        while (getline(fin, line))
        {
            count++;
        }
        fin.close();
    }
    // If file does not exist, count stays 0 -- first ID = 1

    int newID = count + 1;
    string id = "";
    if (newID < 10) id = "000" + to_string(newID);
    else if (newID < 100) id = "00" + to_string(newID);
    else if (newID < 1000) id = "0" + to_string(newID);
    else id = to_string(newID);

    return id;
}
