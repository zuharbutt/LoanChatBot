#ifndef MONTHUTILS_H
#define MONTHUTILS_H

#include <string>

namespace MonthUtils
{
    std::string getMonthName(int monthIndex);
    void parseStartMonth(const std::string& input, int& startMonth, int& startYear);
}

#endif
