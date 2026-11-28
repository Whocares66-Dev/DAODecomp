#pragma once

namespace Fesl
{
class FeslUnknown_0041F960;

// Record filled from a countryList entry in 0x00421B90 through the iterator at
// 0x00425C30.
struct FeslUnknown_00421B90
{
    char description[128];
    char iso[4];
    int age;
    int registrationAge;
    bool emails;

    bool FUN_00421B90(FeslUnknown_0041F960 *owner, int index); // 0x00421B90
};

typedef char FeslUnknown_00421B90_size[sizeof(FeslUnknown_00421B90) == 0x90 ? 1 : -1];
} // namespace Fesl
