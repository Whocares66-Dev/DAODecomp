#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
typedef std::basic_string<unsigned short> DateString;
template<> DateString::~basic_string();
template<> DateString::size_type DateString::find(unsigned short, DateString::size_type) const;
template<> DateString DateString::substr(DateString::size_type, DateString::size_type) const;
template<> DateString& DateString::operator=(const DateString&);
class String { public: int WideToLong(); };
class Offer { public: char pad[0x11c]; DateString unk11C; bool ParseDate(SYSTEMTIME* systemTime); };
// FUNCTION: 0x00498130
bool Offer::ParseDate(SYSTEMTIME* systemTime)
{
    if (!systemTime || !unk11C.length()) return false;
    unsigned int pos = unk11C.find(L'-', 0);
    systemTime->wYear = (WORD)((String*)&unk11C.substr(0, pos))->WideToLong();
    unsigned start = pos + 1;
    bool result = true; result &= (systemTime->wYear != 0) & (pos != -1);
    pos = unk11C.find(L'-', start);
    DateString month = unk11C.substr(start, pos - start);
    if (month.find(L'0', 0) == 0)
        month = reinterpret_cast<const DateString&>(((ECBase::ECString*)&month)->Right(month.length() - 1));
    systemTime->wMonth = (WORD)((String*)&month)->WideToLong();
    start = pos + 1;
    result &= (systemTime->wMonth != 0) & (pos != -1);
    pos = unk11C.find(L'T', start);
    DateString day = unk11C.substr(start, pos - start);
    if (day.find(L'0', 0) == 0)
        day = reinterpret_cast<const DateString&>(((ECBase::ECString*)&day)->Right(day.length() - 1));
    systemTime->wDay = (WORD)((String*)&day)->WideToLong();
    start = pos + 1;
    result &= (systemTime->wDay != 0) & (pos != -1);
    pos = unk11C.find(L':', start);
    DateString hour = unk11C.substr(start, pos - start);
    if (hour.find(L'0', 0) == 0)
        hour = reinterpret_cast<const DateString&>(((ECBase::ECString*)&hour)->Right(hour.length() - 1));
    systemTime->wHour = (WORD)((String*)&hour)->WideToLong();
    result &= (systemTime->wHour != 0) & (pos != -1);
    systemTime->wMinute = 0; systemTime->wSecond = 0; systemTime->wMilliseconds = 0; systemTime->wDayOfWeek = 0;
    return result;
}



