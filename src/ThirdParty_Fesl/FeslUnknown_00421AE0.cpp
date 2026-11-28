#include "Fesl/FeslUnknown_00421AE0.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>

extern unsigned char DAT_00ADFF52[];

namespace Fesl
{

// FUNCTION: 0x00421AE0
FeslUnknown_00421AE0 *FeslUnknown_00421AE0::FUN_00421AE0(FeslUnknown_0041F960 *fields)
{
    owner = fields;
    const char *value = reinterpret_cast<const char *>(fields->FUN_0041FC40("personas.[]"));
    count = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    index = 0;
    return this;
}

// FUNCTION: 0x00421B20
bool FeslUnknown_00421AE0::FUN_00421B20(char *out, int size)
{
    int storage[16];
    char *key = reinterpret_cast<char *>(storage);
    sprintf(key, "personas.%d", index);
    unsigned char *value = owner->FUN_0041FC40(key);
    if (value != 0)
    {
        DirtySDK::TagFieldGetString(value, reinterpret_cast<unsigned char *>(out), size, DAT_00ADFF52);
        ++index;
        return true;
    }
    *out = 0;
    return false;
}

} // namespace Fesl
