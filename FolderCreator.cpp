#include "FolderCreator.h"
#include <iostream>
#include <fstream>
using namespace std;

void FolderCreator::createFolder(const string& appID)
{
    string folderName = "data/" + appID;

    // Try to create data folder first
    ofstream dummy("data/.keep");
    dummy.close();

    // Create folder by creating a dummy file inside (basic method)
    ofstream folderDummy(folderName + "/.keep");
    folderDummy.close();
}

