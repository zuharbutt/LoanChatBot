#include "FileSaver.h"
#include <fstream>
using namespace std;

FileSaver::FileSaver(const string& file)
{
    fileName = file;
}

bool FileSaver::saveLine(const string& lineToSave)
{
    ofstream fout(fileName, ios::out | ios::app);  // open in append mode
    if (!fout.is_open())
    {
        return false; // failed to open file
    }

    fout << lineToSave << endl; // write the line
    fout.close();
    return true; // success
}
