#include "ImagePathHelper.h"

string ImagePathHelper::cnicFront(const string& appID)
{
    return "data/" + appID + "/cnic_front.png";
}

string ImagePathHelper::cnicBack(const string& appID)
{
    return "data/" + appID + "/cnic_back.png";
}

string ImagePathHelper::bill(const string& appID)
{
    return "data/" + appID + "/bill.png";
}

string ImagePathHelper::salary(const string& appID)
{
    return "data/" + appID + "/salary.png";
}
