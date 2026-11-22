#include <windows.h>
namespace std {
class wstring {
public:
    ~wstring();
    unsigned int find(wchar_t c, unsigned int pos) const;
    wstring substr(unsigned int off, unsigned int count) const;
    wstring& operator=(const wstring& other);
    unsigned int length() const { return size; }
    char pad[20]; unsigned int size; unsigned int capacity;
};
}
namespace ECBase { class ECString { public: std::wstring Right(unsigned int count); }; }
class String { public: int WideToLong(); };
class Offer { public: char pad[0x11c]; std::wstring unk11C; bool ParseDate(SYSTEMTIME* systemTime); };
// FUNCTION: 0x00498130
bool Offer::ParseDate(SYSTEMTIME* systemTime)
{
    if (!systemTime || !unk11C.length()) return false;
    unsigned int pos = unk11C.find(L'-', 0);
    systemTime->wYear = (WORD)((String*)&unk11C.substr(0, pos))->WideToLong();
    unsigned start = pos + 1;
    bool result = true; result &= (systemTime->wYear != 0) & (pos != -1);
    pos = unk11C.find(L'-', start);
    std::wstring month = unk11C.substr(start, pos - start);
    if (month.find(L'0', 0) == 0)
        month = ((ECBase::ECString*)&month)->Right(month.length() - 1);
    systemTime->wMonth = (WORD)((String*)&month)->WideToLong();
    start = pos + 1;
    result &= (systemTime->wMonth != 0) & (pos != -1);
    pos = unk11C.find(L'T', start);
    std::wstring day = unk11C.substr(start, pos - start);
    if (day.find(L'0', 0) == 0)
        day = ((ECBase::ECString*)&day)->Right(day.length() - 1);
    systemTime->wDay = (WORD)((String*)&day)->WideToLong();
    start = pos + 1;
    result &= (systemTime->wDay != 0) & (pos != -1);
    pos = unk11C.find(L':', start);
    std::wstring hour = unk11C.substr(start, pos - start);
    if (hour.find(L'0', 0) == 0)
        hour = ((ECBase::ECString*)&hour)->Right(hour.length() - 1);
    systemTime->wHour = (WORD)((String*)&hour)->WideToLong();
    result &= (systemTime->wHour != 0) & (pos != -1);
    systemTime->wMinute = 0; systemTime->wSecond = 0; systemTime->wMilliseconds = 0; systemTime->wDayOfWeek = 0;
    return result;
}



