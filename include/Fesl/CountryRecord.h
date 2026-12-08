#pragma once

namespace Fesl
{
class TxnPacket;

// Record filled from a countryList entry in 0x00421B90 through the iterator at
// 0x00425C30.
struct CountryRecord
{
    char description[128];
    char iso[4];
    int age;
    int registrationAge;
    bool emails;

    bool ReadFromPacket(TxnPacket *owner, int index); // 0x00421B90
};
} // namespace Fesl
