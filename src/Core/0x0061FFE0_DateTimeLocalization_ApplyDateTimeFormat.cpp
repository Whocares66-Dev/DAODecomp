#include <time.h>
namespace std { class wstring { public: int unk0; wchar_t buf[8]; unsigned size, cap; wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); const wchar_t* c_str() const { return cap < 8 ? buf : *(wchar_t**)buf; } }; }
namespace ECBase {
class ECString {
public:
    int unk0; int buf[4]; unsigned size, cap;
    ECString(const wchar_t* s) { ((std::wstring*)this)->std::wstring::wstring(s); }
    ~ECString() { ((std::wstring*)this)->std::wstring::~wstring(); }
    const wchar_t* c_str() const { if (cap >= 8) return *(wchar_t* const*)buf; return (const wchar_t*)buf; }
    bool EqualsNoCase(const wchar_t*);
    void ReplaceAll(const ECString&,const ECString&);
    static void __cdecl Format(void*,const wchar_t*,...);
}; }
struct Stub { void* GetAddress_0xC(); };
struct CClientOptions { char pad[0x118]; Stub unk118; };
extern CClientOptions* g_ClientOptions;
class LocString { public: int unk0; int unk4; ECBase::ECString text; unsigned char tlkFlag, hasText, isLiteral, pad27; LocString(unsigned); ECBase::ECString* GetText(); };
class DateTimeLocalization { public: static void __cdecl ApplyDateTimeFormat(unsigned __int64, ECBase::ECString*); };
// FUNCTION: 0x0061FFE0
void __cdecl DateTimeLocalization::ApplyDateTimeFormat(unsigned __int64 time, ECBase::ECString* formatInOut) {
    tm* t = _localtime64((const __time64_t*)&time);
    int year=t->tm_year+1900; int hour=t->tm_hour; int day=t->tm_mday; int month=t->tm_mon; int minute=t->tm_min;
    std::wstring locale(L"");
    if (g_ClientOptions) locale = *(std::wstring*)g_ClientOptions->unk118.GetAddress_0xC();
    if (day == 1 && ((ECBase::ECString*)&locale)->EqualsNoCase(L"fr-fr")) {
        formatInOut->ReplaceAll(ECBase::ECString(L"[d]"), ECBase::ECString(L"%der"));
    }
    formatInOut->ReplaceAll(ECBase::ECString(L"[d]"), ECBase::ECString(L"%d"));
    ECBase::ECString::Format(formatInOut, formatInOut->c_str(), day);
    formatInOut->ReplaceAll(ECBase::ECString(L"[dd]"), ECBase::ECString(L"%02d"));
    ECBase::ECString::Format(formatInOut, formatInOut->c_str(), day);
    formatInOut->ReplaceAll(ECBase::ECString(L"[mon]"), ECBase::ECString(L"%ls"));
    { static const unsigned s_monthNameStringIds[] = {0x52433,0x52434,0x52435,0x52436,0x52437,0x52438,0x52439,0x5243a,0x5243b,0x5243c,0x5243d,0x5243e}; ECBase::ECString::Format(formatInOut, formatInOut->c_str(), LocString(s_monthNameStringIds[month]).GetText()->c_str()); }
    formatInOut->ReplaceAll(ECBase::ECString(L"[M]"), ECBase::ECString(L"%d"));
    int monthNumber=month;
    ECBase::ECString::Format(formatInOut, formatInOut->c_str(), monthNumber+1);
    formatInOut->ReplaceAll(ECBase::ECString(L"[MM]"), ECBase::ECString(L"%02d"));
    ECBase::ECString::Format(formatInOut, formatInOut->c_str(), monthNumber+1);
    formatInOut->ReplaceAll(ECBase::ECString(L"[yyyy]"), ECBase::ECString(L"%d"));
    ECBase::ECString::Format(formatInOut, formatInOut->c_str(), year);
    formatInOut->ReplaceAll(ECBase::ECString(L"[12h]"), ECBase::ECString(L"%d"));
    int hour12;
    if (hour >= 13) hour12=hour-12;
    else if (hour == 0) hour12=12;
    else hour12=hour;
    ECBase::ECString::Format(formatInOut, formatInOut->c_str(), hour12);
    formatInOut->ReplaceAll(ECBase::ECString(L"[24h]"), ECBase::ECString(L"%d"));
    ECBase::ECString::Format(formatInOut, formatInOut->c_str(), hour);
    formatInOut->ReplaceAll(ECBase::ECString(L"[AM/PM]"), ECBase::ECString(L"%ls"));
    { ECBase::ECString::Format(formatInOut, formatInOut->c_str(), LocString(hour >= 12 ? 0x52440 : 0x5243f).GetText()->c_str()); }
    formatInOut->ReplaceAll(ECBase::ECString(L"[mm]"), ECBase::ECString(L"%02d"));
    ECBase::ECString::Format(formatInOut, formatInOut->c_str(), minute);
}


