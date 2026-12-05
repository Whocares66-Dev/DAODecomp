// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>

namespace Fesl
{

// FUNCTION: 0x00422500
bool TagFieldReader::FUN_00422500(const char *key, char *out, int size, bool raw)
{
    char buffer[128];
    if (!raw)
        _snprintf(buffer, 128, "%s%s%s", prefix, key, suffix);
    const char *value = owner->Find(raw ? key : buffer);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, out, size, "");
        return true;
    }
    *out = 0;
    return false;
}

// FUNCTION: 0x004225A0
bool TagFieldReader::FUN_004225A0(const char *key, char fallback, char raw)
{
    char buffer[128];
    if (!raw)
        _snprintf(buffer, 128, "%s%s%s", prefix, key, suffix);
    const char &first = raw ? *key : *buffer;
    TxnPacket *fields = owner;
    int defaultValue = fallback != 0;
    const char *value = fields->Find(&first);
    int result = value ? DirtySDK::TagFieldGetNumber(value, defaultValue) : defaultValue;
    return result != 0;
}

} // namespace Fesl
