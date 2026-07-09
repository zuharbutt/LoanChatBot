#ifndef APPLICATIONSSAVER_H
#define APPLICATIONSSAVER_H

#include <string>
using namespace std;

class ApplicationsSaver
{
public:
    static bool saveApplication(const string& fullApplicationLine, const string& fileName);
};

#endif
