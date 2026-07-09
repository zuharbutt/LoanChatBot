#include "ApplicationsSaver.h"
#include "FileSaver.h"

bool ApplicationsSaver::saveApplication(const string& fullApplicationLine, const string& fileName)
{
    FileSaver saver(fileName);
    return saver.saveLine(fullApplicationLine);
}
