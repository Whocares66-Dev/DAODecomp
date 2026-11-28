#pragma once
// Fesl::FeslDate, read from the exe. Size 8, vftable 0x00AE8840 of 7 slots, no
// base (RTTI lists only itself). Size: the constructor 0x0041D4F0 stores the
// vftable and bytes/word at +4, +5, +6 only; the container built at 0x00431350
// constructs one at +0x148 (`lea ecx,[esi+0x148]; call 0x0041D4F0`) and its
// next member is the byte at +0x150, so the object ends at +8 at the latest,
// and the word at +6 puts the end at +8 at the earliest. The vftable's slot
// targets are unnamed in the library; their roles are read from the code (names
// INFERRED).
#include <stddef.h>

namespace Fesl
{
class FeslUnknown_0041DD20;

class FeslDate
{
  public:
    FeslDate(); // 0x0041D4F0: month 1, day 1, year 0x7B2 (1970)
    virtual __forceinline ~FeslDate()
    {
    }                                    // slot 0, 0x0041CF00 (scalar deleting: stores the
                                         // vftable, then operator delete when bit 0 of the flag)
    virtual int Parse(const char *text); // slot 1, 0x0041D820 (ret 4): sscanf of the text, then
                                         // the same range checks as SetDate; 0 on success
    virtual void SetToNow();             // slot 2, 0x0041D8C0: _time64/_localtime64 into the three fields
    virtual int ToString(char *buffer,
                         unsigned int size);                   // slot 3, 0x0041D920 (ret 8): _snprintf of the
                                                               // month, day and year
    virtual bool IsEqual(const FeslUnknown_0041DD20 *range);   // slot 4, 0x00422B60 (ret 4): a
                                                               // comparison through 0x0041DD20 == 0
    virtual bool IsLess(const FeslUnknown_0041DD20 *range);    // slot 5, 0x00422B80 (ret 4): the comparison < 0
    virtual bool IsGreater(const FeslUnknown_0041DD20 *range); // slot 6, 0x00422BA0 (ret 4): the comparison > 0
    const char *FUN_0041D730(const int *month);                // 0x0041D730: month number -> 3-letter abbreviation
    int FUN_0041D510(signed char value);                       // 0x0041D510
    int FUN_0041D590(const char *text, int *month);            // 0x0041D590
    int SetDate(int month, signed char day, short year);       // 0x0041D7E0

  private:
    __forceinline int SetParsedMonth(int value)
    {
        if (value > 0 && value < 13)
        {
            month = static_cast<signed char>(value);
            return 0;
        }
        return -2;
    }

    __forceinline void SetLocalDate(int newMonth, signed char newDay, short newYear)
    {
        if (newMonth - 1U <= 11)
        {
            month = static_cast<signed char>(newMonth);
            if (newYear >= 1900)
            {
                year = newYear;
                FUN_0041D510(newDay);
            }
        }
    }

    __forceinline int SetMonth(int value)
    {
        if (value - 1U <= 11)
        {
            month = static_cast<signed char>(value);
            return 0;
        }
        return -2;
    }

    __forceinline int SetYear(short value)
    {
        if (value >= 1900)
        {
            year = value;
            return 0;
        }
        return -4;
    }

  public:
    FeslDate &operator=(const FeslDate &other); // 0x0041D9A0 (ret 4): copies the
                                                // three fields, not the vftable

    signed char month; // +0x4
    signed char day;   // +0x5
    short year;        // +0x6
};
} // namespace Fesl

typedef char Fesl__FeslDate_off_month[offsetof(Fesl::FeslDate, month) == 0x4 ? 1 : -1];
typedef char Fesl__FeslDate_off_year[offsetof(Fesl::FeslDate, year) == 0x6 ? 1 : -1];
typedef char Fesl__FeslDate_size[sizeof(Fesl::FeslDate) == 0x8 ? 1 : -1];
