// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/PersonaListReader.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>

namespace Fesl
{
// FUNCTION: 0x00421AE0
PersonaListReader *PersonaListReader::Init(TxnPacket *fields)
{
    owner = fields;
    const char *value = fields->Find("personas.[]");
    count = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    index = 0;
    return this;
}

// FUNCTION: 0x00421B20
bool PersonaListReader::ReadNext(char *out, int size)
{
    char key[64];
    sprintf(key, "personas.%d", index);
    const char *value = owner->Find(key);
    if (value != 0)
    {
        DirtySDK::TagFieldGetString(value, out, size, "");
        ++index;
        return true;
    }
    *out = 0;
    return false;
}
} // namespace Fesl
