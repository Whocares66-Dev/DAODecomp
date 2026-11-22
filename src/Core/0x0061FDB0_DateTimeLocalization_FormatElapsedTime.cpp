#pragma optimize("", off)
#define __forceinline __declspec(noinline) inline
#include "ECBase/ECString.h"
#undef __forceinline
#pragma optimize("", on)


__forceinline unsigned Smaller(unsigned a, unsigned b)
{
    return a < b ? a : b;
}

// Own temporary string storage without invoking the default constructor.
class ElapsedString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
public:
    __forceinline ElapsedString(const wchar_t* text) {
        ((std::wstring*)this)->std::basic_string<wchar_t>::basic_string(text);
    }
    __forceinline ~ElapsedString() {
        ((ECBase::ECString*)this)->~ECString();
    }
};

class DateTimeLocalization {
public:
    static bool ReadColumn(unsigned int columnHash, ECBase::ECString* outString);
    static void __cdecl FormatElapsedTime(int seconds, ECBase::ECString* outString);
};

__forceinline const wchar_t* ElapsedFormatPtr(ECBase::ECString* s)
{
    if (s->_Myres >= 8) {
        return s->heap;
    }
    return s->buffer;
}

__forceinline const wchar_t* ElapsedMinuteFormatPtr(ECBase::ECString* s)
{
    if (Smaller(s->_Myres, 8) == 8) {
        return s->heap;
    }
    return s->buffer;
}

__forceinline const wchar_t* ElapsedFormatPtrLast(ECBase::ECString* s)
{
    const wchar_t* p = s->buffer;
    if (Smaller(s->_Myres, 8) == 8) {
        p = s->heap;
    }
    return p;
}

#pragma inline_depth(0)

// FUNCTION: 0x0061FDB0
void __cdecl DateTimeLocalization::FormatElapsedTime(int seconds, ECBase::ECString* outString)
{
    int minutes = 0;
    int hours = 0;
    int secs = 0;
    if (seconds > 0) {
        minutes = seconds / 60;
        secs = seconds - minutes * 60;
        hours = minutes / 60;
        minutes += hours * -60;
    }
    DateTimeLocalization::ReadColumn(0x9c75fe7c, outString);
    {
        ElapsedString to(L"%d");
        ElapsedString from(L"[hh]");
        outString->ReplaceAll((ECBase::ECString*)&from, (ECBase::ECString*)&to);
    }
    ECBase::ECString::Format(outString, (unsigned short*)ElapsedFormatPtr(outString), hours);
    {
        ElapsedString to(L"%02d");
        ElapsedString from(L"[mm]");
        outString->ReplaceAll((ECBase::ECString*)&from, (ECBase::ECString*)&to);
    }
    ECBase::ECString::Format(outString, (unsigned short*)ElapsedMinuteFormatPtr(outString), minutes);
    {
        ElapsedString to(L"%02d");
        ElapsedString from(L"[ss]");
        outString->ReplaceAll((ECBase::ECString*)&from, (ECBase::ECString*)&to);
    }
    ECBase::ECString::Format(outString, (unsigned short*)ElapsedFormatPtrLast(outString), secs);
}
