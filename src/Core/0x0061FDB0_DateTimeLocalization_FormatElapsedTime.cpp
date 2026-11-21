__forceinline unsigned Smaller(unsigned a, unsigned b)
{
    return a < b ? a : b;
}

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t inlineText[8];
        wchar_t* heapText;
    };
    unsigned length;
    unsigned capacity;
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    __forceinline ECString(const wchar_t* text) : std::wstring(text) {}
    void ReplaceAll(ECString* from, ECString* to);
    static void __cdecl Format(ECString* dest, const wchar_t* format, ...);
};
}

class DateTimeLocalization {
public:
    static bool ReadColumn(unsigned int columnHash, ECBase::ECString* outString);
    static void __cdecl FormatElapsedTime(int seconds, ECBase::ECString* outString);
};

__forceinline const wchar_t* ElapsedFormatPtr(ECBase::ECString* s)
{
    if (s->capacity >= 8) {
        return s->heapText;
    }
    return s->inlineText;
}

__forceinline const wchar_t* ElapsedMinuteFormatPtr(ECBase::ECString* s)
{
    if (Smaller(s->capacity, 8) == 8) {
        return s->heapText;
    }
    return s->inlineText;
}

__forceinline const wchar_t* ElapsedFormatPtrLast(ECBase::ECString* s)
{
    const wchar_t* p = s->inlineText;
    if (Smaller(s->capacity, 8) == 8) {
        p = s->heapText;
    }
    return p;
}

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
        ECBase::ECString to(L"%d");
        ECBase::ECString from(L"[hh]");
        outString->ReplaceAll(&from, &to);
    }
    ECBase::ECString::Format(outString, ElapsedFormatPtr(outString), hours);
    {
        ECBase::ECString to(L"%02d");
        ECBase::ECString from(L"[mm]");
        outString->ReplaceAll(&from, &to);
    }
    ECBase::ECString::Format(outString, ElapsedMinuteFormatPtr(outString), minutes);
    {
        ECBase::ECString to(L"%02d");
        ECBase::ECString from(L"[ss]");
        outString->ReplaceAll(&from, &to);
    }
    ECBase::ECString::Format(outString, ElapsedFormatPtrLast(outString), secs);
}
