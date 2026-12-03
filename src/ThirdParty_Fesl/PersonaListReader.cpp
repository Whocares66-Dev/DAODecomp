// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/PersonaListReader.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>

namespace Fesl
{
// FUNCTION: 0x00421AE0
PersonaListReader *PersonaListReader::FUN_00421AE0(TxnPacket *fields)
{
    owner = fields;
    const char *value = reinterpret_cast<const char *>(fields->FUN_0041FC40("personas.[]"));
    count = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    index = 0;
    return this;
}

// FUNCTION: 0x00421B20
bool PersonaListReader::FUN_00421B20(char *out, int size)
{
    int storage[16];
    char *key = reinterpret_cast<char *>(storage);
    sprintf(key, "personas.%d", index);
    unsigned char *value = owner->FUN_0041FC40(key);
    if (value != 0)
    {
        DirtySDK::TagFieldGetString(value, reinterpret_cast<unsigned char *>(out), size, (unsigned char *)"");
        ++index;
        return true;
    }
    *out = 0;
    return false;
}
} // namespace Fesl
