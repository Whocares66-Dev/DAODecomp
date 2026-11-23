#include "ECBase/ECString.h"

// Keep the original out-of-line standard-allocator temporary calls.
template<> __declspec(noinline) std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> __declspec(noinline) std::basic_string<wchar_t>::~basic_string();

// Use integer storage to preserve the original /GS frame. These short-lived
// replacement strings use the standard allocator, as their call targets show.
class ElapsedString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
public:
    __forceinline ElapsedString(const wchar_t* text) {
        ((std::wstring*)this)->std::basic_string<wchar_t>::basic_string(text);
    }
    __forceinline ~ElapsedString() {
        ((std::wstring*)this)->~basic_string();
    }
};

class DateTimeLocalization {
public:
    static bool ReadColumn(unsigned int columnHash, ECBase::ECString* outString);
    static void __cdecl FormatElapsedTime(int seconds, ECBase::ECString* outString);
};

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
    ECBase::ECString::Format(outString, (unsigned short*)outString->c_str(), hours);
    {
        ElapsedString to(L"%02d");
        ElapsedString from(L"[mm]");
        outString->ReplaceAll((ECBase::ECString*)&from, (ECBase::ECString*)&to);
    }
    ECBase::ECString::Format(outString, (unsigned short*)outString->c_str(), minutes);
    {
        ElapsedString to(L"%02d");
        ElapsedString from(L"[ss]");
        outString->ReplaceAll((ECBase::ECString*)&from, (ECBase::ECString*)&to);
    }
    ECBase::ECString::Format(outString, (unsigned short*)outString->c_str(), secs);
}
