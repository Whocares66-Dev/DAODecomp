// The original translation unit of the object 0x00498130..0x004988B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Offer.h"
#include "ATL/CW2AEX.h"
#include <string>
#include "ECBase/ECString.h"
#include <windows.h>

// FUNCTION: 0x00498130
bool Offer::ParseDate(SYSTEMTIME *systemTime)
{
    if (!systemTime || !grantDate.length())
    {
        return false;
    }

    unsigned int pos = grantDate.find(L'-', 0);
    systemTime->wYear = (WORD)grantDate.CheckedSubstring(0, pos).WideToLong();
    unsigned start = pos + 1;
    bool result = true;
    result &= (systemTime->wYear != 0) & (pos != -1);
    pos = grantDate.find(L'-', start);
    ECBase::ECString month = grantDate.CheckedSubstring(start, pos - start);
    if (month.find(L'0', 0) == 0)
    {
        month = month.Right(month.length() - 1);
    }
    systemTime->wMonth = (WORD)month.WideToLong();
    start = pos + 1;
    result &= (systemTime->wMonth != 0) & (pos != -1);
    pos = grantDate.find(L'T', start);
    ECBase::ECString day = grantDate.CheckedSubstring(start, pos - start);
    if (day.find(L'0', 0) == 0)
    {
        day = day.Right(day.length() - 1);
    }
    systemTime->wDay = (WORD)day.WideToLong();
    start = pos + 1;
    result &= (systemTime->wDay != 0) & (pos != -1);
    pos = grantDate.find(L':', start);
    ECBase::ECString hour = grantDate.CheckedSubstring(start, pos - start);
    if (hour.find(L'0', 0) == 0)
    {
        hour = hour.Right(hour.length() - 1);
    }
    systemTime->wHour = (WORD)hour.WideToLong();
    result &= (systemTime->wHour != 0) & (pos != -1);
    systemTime->wMinute = 0;
    systemTime->wSecond = 0;
    systemTime->wMilliseconds = 0;
    systemTime->wDayOfWeek = 0;
    return result;
}

// FUNCTION: 0x00498830
void Offer::MarkStaleIfOlderThanADay()
{
    SYSTEMTIME now;
    SYSTEMTIME date;
    double nowVariant;
    double dateVariant;
    int r;

    isOlderThanADay = 0;
    GetSystemTime(&now);
    if (ParseDate(&date))
    {
        SystemTimeToVariantTime(&now, &nowVariant);
        SystemTimeToVariantTime(&date, &dateVariant);
        if (nowVariant - dateVariant > 1.0)
        {
            r = 1;
        }
        else
        {
            r = 0;
        }
        isOlderThanADay = r;
    }
}
