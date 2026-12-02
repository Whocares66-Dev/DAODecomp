// The original translation unit of the object 0x00498130..0x004988B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Offer.h"
#include "ATL/CW2AEX.h"
#include <string>
#include "ECBase/ECString.h"
#include <windows.h>

template <> std::basic_string<wchar_t>::basic_string();

template <> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t> &);

template <> std::basic_string<wchar_t>::~basic_string();

template <> std::basic_string<wchar_t> &std::basic_string<wchar_t>::operator=(const std::basic_string<wchar_t> &);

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

#include <string.h>
#include <stdlib.h>
#include "GUI/DragonAgeGUISystem.h"
#define LOCSTRING_DTOR
#include <PopupData.h>
#include "LockerManager.h"
#include "CClientExoApp.h"
#pragma inline_depth(0)

__forceinline LocString::~LocString()
{
}

#pragma inline_depth(255)

// Character storage preserves the original /GS local ordering.
class PopupStorage
{
  public:
    char storage[sizeof(PopupData)];
    __forceinline PopupStorage()
    {
        ((PopupData *)storage)->PopupData::PopupData();
    }
    __forceinline ~PopupStorage()
    {
        ((PopupData *)storage)->~PopupData();
    }
};

class VObj
{
  public:
    virtual void *vf00();
    virtual void *vf04();
    virtual void *vf08();
    virtual void *vf0C();
    virtual void *vf10();
    virtual void *vf14();
    virtual void *vf18();
    virtual void *vf1C();
    virtual void *vf20();
    virtual void *vf24();
    virtual void *vf28();
    virtual void *vf2C();
    virtual void *vf30();
    virtual void *vf34();
    virtual void *vf38();
    virtual void *vf3C();
    virtual void *vf40();
    virtual void *vf44();
    virtual void *vf48();
    virtual void *vf4C();
    virtual void *vf50();
    virtual void *vf54();
    virtual void *vf58();
    virtual void *vf5C();
    virtual void *vf60();
    virtual void *vf64();
    virtual void *vf68();
    void FUN_0041E010(void *buf);
};

#define AS(p) ((VObj *)(p))

VObj *FUN_0041E250();

VObj *FUN_0041E260();

int FUN_00A1D750(void *a, void (*cb)(void *, int, void *, void *), void *c);

void FUN_00A1D890(int a, void *b, void *c);

void FUN_00A1D8D0(int a, void *b, void *c);

#pragma inline_depth(1)
