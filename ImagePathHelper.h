#ifndef IMAGEPATHHELPER_H
#define IMAGEPATHHELPER_H

#include <string>
using namespace std;

class ImagePathHelper
{
public:
    static string cnicFront(const string& appID);
    static string cnicBack(const string& appID);
    static string bill(const string& appID);
    static string salary(const string& appID);
};

#endif
