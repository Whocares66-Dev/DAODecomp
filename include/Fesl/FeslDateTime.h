#pragma once
// Fesl::FeslDateTime, read from the exe. Size 0xC, vftable 0x00AE8988 of 7
// slots; RTTI lists Fesl::FeslDate as its only base (mdisp 0). The constructor
// 0x0041D9C0 stores month 1, day 1, year 0x7B2 at +4/+5/+6 (the FeslDate
// constructor, inlined), the vftable, then hour, minute and second at +8, +9,
// +A. Slot 0 is FeslDate's scalar deleting destructor 0x0041CF00 (the derived
// one is identical and folded into it); slots 4-6 are inherited.
#include "Fesl/FeslDate.h"
#include <stddef.h>

namespace Fesl
{
class FeslDateTime : public FeslDate
{
  public:
    FeslDateTime(); // 0x0041D9C0
    FeslDateTime(const FeslDateTime &other)
        : FeslDate(other), hour(other.hour), minute(other.minute), second(other.second)
    {
    }
    __forceinline ~FeslDateTime()
    {
    }
    virtual int Parse(const char *text);                   // slot 1, 0x0041DA80: "%3s-%02d-%4d %02d:%02d:%02d"
    virtual void SetToNow();                               // slot 2, 0x00422BC0: _time64 into FUN_0041DB20
    virtual int ToString(char *buffer, unsigned int size); // slot 3, 0x0041DBE0: "... UTC"
    // 0x0041D9F0 (ret 0x18): validates and stores month, year, day, hour,
    // minute and second; 0 on success, else the first failing check's code.
    int SetDateTime(int newMonth, signed char newDay, short newYear, unsigned char newHour, unsigned char newMinute,
                    unsigned char newSecond);
    int SetFromTime64(__int64 time);                  // 0x0041DB20: _gmtime64 into FUN_0041D9F0
    __int64 ToTime64();                               // 0x0041DB90: _mkgmtime64 of the fields
    FeslDateTime &operator=(const FeslDateTime &rhs); // 0x0041DC30: copies the six fields
    bool operator<(const FeslDateTime &rhs) const;    // 0x0041DC70
    bool operator==(const FeslDateTime &rhs) const;   // 0x0041DCE0

  private:
    __forceinline int SetHour(unsigned char value)
    {
        if (value <= 24)
        {
            hour = value;
            return 0;
        }
        return -5;
    }
    __forceinline int SetMinute(unsigned char value)
    {
        if (value <= 59)
        {
            minute = value;
            return 0;
        }
        return -6;
    }
    __forceinline int SetSecond(unsigned char value)
    {
        if (value <= 59)
        {
            second = value;
            return 0;
        }
        return -7;
    }

  public:
    signed char hour;   // +0x8
    signed char minute; // +0x9
    signed char second; // +0xA
};
} // namespace Fesl

typedef char Fesl__FeslDateTime_off_hour[offsetof(Fesl::FeslDateTime, hour) == 0x8 ? 1 : -1];
typedef char Fesl__FeslDateTime_off_second[offsetof(Fesl::FeslDateTime, second) == 0xA ? 1 : -1];
typedef char Fesl__FeslDateTime_size[sizeof(Fesl::FeslDateTime) == 0xC ? 1 : -1];
