// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/CountryRecord.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>
#include <string.h>

namespace Fesl
{
__forceinline bool ReadString(TxnPacket *owner, const char *key, char *out, int length)
{
    unsigned char *value = owner->FUN_0041FC40(key);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, reinterpret_cast<unsigned char *>(out), length, (unsigned char *)"");
        return true;
    }
    out[0] = 0;
    return false;
}

__forceinline int ReadNumber(TxnPacket *owner, const char *key, int def)
{
    unsigned char *value = owner->FUN_0041FC40(key);
    return value ? DirtySDK::TagFieldGetNumber(reinterpret_cast<const char *>(value), def) : def;
}

// FUNCTION: 0x00421B90
bool CountryRecord::FUN_00421B90(TxnPacket *owner, int index)
{
    struct
    {
        int data[16];
    } buffer;
    char *key = (char *)&buffer;
    key[0] = 0;
    memset(key + 1, 0, 63);
    sprintf(key, "countryList.%d.description", index);
    if (!ReadString(owner, key, description, 128))
        return false;
    sprintf(key, "countryList.%d.ISOCode", index);
    ReadString(owner, key, iso, 4);
    sprintf(key, "countryList.%d.parentalControlAgeLimit", index);
    age = ReadNumber(owner, key, 18);
    sprintf(key, "countryList.%d.registrationAgeLimit", index);
    registrationAge = ReadNumber(owner, key, 13);
    sprintf(key, "countryList.%d.allowEmailsDefaultValue", index);
    emails = ReadNumber(owner, key, 0) != 0;
    return true;
}
} // namespace Fesl
