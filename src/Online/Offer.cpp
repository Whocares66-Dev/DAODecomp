#include "Offer.h"
#include <string>
#include "ECBase/ECString.h"
#include <windows.h>

template<> std::basic_string<wchar_t>::basic_string();

template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);

template<> std::basic_string<wchar_t>::~basic_string();

template<> std::basic_string<wchar_t>& std::basic_string<wchar_t>::operator=(const std::basic_string<wchar_t>&);

// From src/Online/0x00497360_Offer_Offer.cpp
// FUNCTION: 0x00497360
Offer::Offer()
{
}

// From src/Online/0x00497460_Offer_Offer.cpp
// FUNCTION: 0x00497460
Offer::~Offer()
{
}

// From src/Online/0x00497B90_Offer_Offer_constOffer.cpp
// FUNCTION: 0x00497B90
Offer::Offer(const Offer& other)
    : unk00(other.unk00),
      unk1C(other.unk1C),
      unk38(other.unk38),
      unk54(other.unk54),
      unk58(other.unk58),
      unk74(other.unk74),
      unk90(other.unk90),
      unkAC(other.unkAC),
      unkC8(other.unkC8),
      unkE4(other.unkE4),
      unk100(other.unk100),
      unk11C(other.unk11C),
      unk138(other.unk138),
      unk154(other.unk154)
{
    unk170 = other.unk170;
    unk171 = other.unk171;
    unk172 = other.unk172;
    unk173 = other.unk173;
}

// From src/Online/0x00497DD0_Offer_operator.cpp
// FUNCTION: 0x00497DD0
Offer& Offer::operator=(const Offer& other)
{
    unk00 = other.unk00;
    unk1C = other.unk1C;
    unk38 = other.unk38;
    unk54 = other.unk54;
    unk58 = other.unk58;
    unk74 = other.unk74;
    unk90 = other.unk90;
    unkAC = other.unkAC;
    unkC8 = other.unkC8;
    unkE4 = other.unkE4;
    unk100 = other.unk100;
    unk11C = other.unk11C;
    unk138 = other.unk138;
    unk154 = other.unk154;
    unk170 = other.unk170;
    unk171 = other.unk171;
    unk172 = other.unk172;
    unk173 = other.unk173;
    return *this;
}

// FUNCTION: 0x00498130
bool Offer::ParseDate(SYSTEMTIME* systemTime)
{
    if (!systemTime || !unk11C.length()) {
        return false;
    }

    unsigned int pos = unk11C.find(L'-', 0);
    systemTime->wYear = (WORD)unk11C.CheckedSubstring(0, pos).WideToLong();
    unsigned start = pos + 1;
    bool result = true;
    result &= (systemTime->wYear != 0) & (pos != -1);
    pos = unk11C.find(L'-', start);
    ECBase::ECString month = unk11C.CheckedSubstring(start, pos - start);
    if (month.find(L'0', 0) == 0) {
        month = month.Right(month.length() - 1);
    }
    systemTime->wMonth = (WORD)month.WideToLong();
    start = pos + 1;
    result &= (systemTime->wMonth != 0) & (pos != -1);
    pos = unk11C.find(L'T', start);
    ECBase::ECString day = unk11C.CheckedSubstring(start, pos - start);
    if (day.find(L'0', 0) == 0) {
        day = day.Right(day.length() - 1);
    }
    systemTime->wDay = (WORD)day.WideToLong();
    start = pos + 1;
    result &= (systemTime->wDay != 0) & (pos != -1);
    pos = unk11C.find(L':', start);
    ECBase::ECString hour = unk11C.CheckedSubstring(start, pos - start);
    if (hour.find(L'0', 0) == 0) {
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

    unk173 = 0;
    GetSystemTime(&now);
    if (ParseDate(&date)) {
        SystemTimeToVariantTime(&now, &nowVariant);
        SystemTimeToVariantTime(&date, &dateVariant);
        if (nowVariant - dateVariant > 1.0) {
            r = 1;
        } else {
            r = 0;
        }
        unk173 = r;
    }
}

// FUNCTION: 0x00498C10
Offer::Offer(const ECBase::ECString& p1, const ECBase::ECString& p2, const ECBase::ECString& p3, ECBase::ECString* p4,
             const ECBase::ECString& p5, const ECBase::ECString& p6, const ECBase::ECString& p7, const ECBase::ECString& p8,
             const ECBase::ECString& p9, const ECBase::ECString& p10, const ECBase::ECString& p11, const ECBase::ECString& p12,
             const ECBase::ECString& p13, const ECBase::ECString& p14,
             unsigned char p15, unsigned char p16, unsigned char p17)
    : unk00(p1), unk1C(p2), unk38(p3), unk58(p5), unk74(p6), unk90(p7), unkAC(p8), unkC8(p9),
      unkE4(p10), unk100(p11), unk11C(p12), unk138(p13), unk154(p14)
{
    unk170 = p15;
    unk171 = p16;
    unk172 = p17;
    unk173 = 0;
    unk54 = p4->WideToLong();
    MarkStaleIfOlderThanADay();
}
