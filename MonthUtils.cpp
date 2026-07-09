#include "MonthUtils.h"
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

string MonthUtils::getMonthName(int monthIndex)
{
    static vector<string> months =
    {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    return months[monthIndex - 1];
}

void MonthUtils::parseStartMonth(const string& input, int& startMonth, int& startYear)
{
    string monthName;
    stringstream ss(input);
    ss >> monthName >> startYear;

    // Make first letter uppercase
    monthName[0] = toupper(monthName[0]);
    for (int i = 1; i < monthName.size(); i++)
        monthName[i] = tolower(monthName[i]);

    static vector<string> months =
    {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    for (int i = 0; i < 12; i++)
    {
        if (months[i] == monthName)
        {
            startMonth = i + 1;
            return;
        }
    }

    startMonth = 1; // Default
}
