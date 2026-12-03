#pragma once
#include "Fesl/LoginCredentials.h"
#include <stddef.h>
#include <string.h>

namespace Fesl
{

// The 0x4BC-byte activation record of handler 10: its OnActivate (0x00435FE0) copies a record of type 4 into the
// handler at +0x10 with the out-of-line assignment 0x00431D70, then passes countryCode to 0x00435560.
struct CountryActivation
{
    // The inline default construction in 0x00432A00.
    __forceinline CountryActivation() : type(4)
    {
        countryCode[0] = 0;
        mode = 0;
        optInFlag = 0;
    }
    CountryActivation(int mode, const LoginCredentials &data, bool optInFlag, int countryFlags); // 0x004321C0
    // A record carrying only a country code (handler 9's vf28, 0x004328C0).
    __forceinline CountryActivation(int mode, const char *country) : type(4)
    {
        if (country)
            strncpy(countryCode, country, sizeof(countryCode));
        else
            countryCode[0] = 0;
        this->mode = mode;
        optInFlag = false;
        countryFlags = 0;
    }
    CountryActivation &operator=(const CountryActivation &other); // 0x00431D70

    int type;              // +0x000, 4
    LoginCredentials data; // +0x004
    int mode;              // +0x4AC
    char countryCode[4];   // +0x4B0
    bool optInFlag;        // +0x4B4
    int countryFlags;      // +0x4B8
};

typedef char CountryActivation_size[sizeof(CountryActivation) == 0x4BC ? 1 : -1];

} // namespace Fesl
