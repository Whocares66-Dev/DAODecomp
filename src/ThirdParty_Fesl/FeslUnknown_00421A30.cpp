#include "Fesl/FeslUnknown_00421A30.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "DirtySDK/TagField.h"
#include <intrin.h>
#include <stdio.h>

extern unsigned char DAT_00ADFF52[];

namespace Fesl
{

// FUNCTION: 0x00421A30
FeslUnknown_00421A30 *FeslUnknown_00421A30::FUN_00421A30(FeslUnknown_0041F960 *fields)
{
    owner = fields;
    const char *value = reinterpret_cast<const char *>(fields->FUN_0041FC40("names.[]"));
    if (value)
    {
        count = DirtySDK::TagFieldGetNumber(value, 0);
        index = 0;
    }
    else
    {
        const struct
        {
            int count, index;
        } empty = {};
        count = empty.count;
        _ReadWriteBarrier();
        index = empty.index;
    }
    return this;
}

// FUNCTION: 0x00421A70
bool FeslUnknown_00421A30::FUN_00421A70(char *out, int size)
{
    int storage[16];
    char *key = reinterpret_cast<char *>(storage);
    sprintf(key, "names.%d", index);
    unsigned char *value = owner->FUN_0041FC40(key);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, reinterpret_cast<unsigned char *>(out), size, DAT_00ADFF52);
        ++index;
        return true;
    }
    *out = 0;
    return false;
}

} // namespace Fesl
