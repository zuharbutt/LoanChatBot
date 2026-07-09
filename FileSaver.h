#ifndef FILESAVER_H
#define FILESAVER_H

#include <string>
using namespace std;

class FileSaver
{
private:
    string fileName;  // The file to save data in

public:
    // Constructor: set the filename
    FileSaver(const string& file);

    // Save a single line (append at the end)
    bool saveLine(const string& lineToSave);
};

#endif
