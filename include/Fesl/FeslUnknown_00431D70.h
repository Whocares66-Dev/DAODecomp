#pragma once
#include "Fesl/FeslUnknown_004311F0.h"
#include <stddef.h>
#include <string.h>

namespace Fesl
{

// The 0x4BC-byte activation record of handler 10: its OnActivate (0x00435FE0) copies a record of type 4 into the
// handler at +0x10 with the out-of-line assignment 0x00431D70, then passes countryCode to 0x00435560.
struct FeslUnknown_00431D70
{
    // The inline default construction in 0x00432A00.
    __forceinline FeslUnknown_00431D70() : type(4)
    {
        countryCode[0] = 0;
        mode = 0;
        unk4B4 = 0;
    }
    FeslUnknown_00431D70(int mode, const FeslUnknown_004311F0 &data, bool unk4B4, int unk4B8); // 0x004321C0
    // A record carrying only a country code (handler 9's vf28, 0x004328C0).
    __forceinline FeslUnknown_00431D70(int mode, const char *country) : type(4)
    {
        if (country)
            strncpy(countryCode, country, sizeof(countryCode));
        else
            countryCode[0] = 0;
        this->mode = mode;
        unk4B4 = false;
        unk4B8 = 0;
    }
    FeslUnknown_00431D70 &operator=(const FeslUnknown_00431D70 &other); // 0x00431D70

    int type;                  // +0x000, 4
    FeslUnknown_004311F0 data; // +0x004
    int mode;                  // +0x4AC
    char countryCode[4];       // +0x4B0
    bool unk4B4;               // +0x4B4
    int unk4B8;                // +0x4B8
};

typedef char FeslUnknown_00431D70_size[sizeof(FeslUnknown_00431D70) == 0x4BC ? 1 : -1];

} // namespace Fesl
