// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>
#include <stdlib.h>

namespace Fesl
{

// FUNCTION: 0x00425DA0
void TagFieldReader::GetStringField(const char *key, char *out, int size)
{
    FUN_00422500(key, out, size, false);
}

// FUNCTION: 0x00425DC0
void TagFieldReader::FUN_00425DC0(const char *key, char fallback)
{
    FUN_004225A0(key, fallback, 0);
}

// FUNCTION: 0x00425DE0
int TagFieldReader::FUN_00425DE0(const char *key, int fallback)
{
    char buffer[128];
    _snprintf(buffer, 128, "%s%s%s", prefix, key, suffix);
    TxnPacket *fields = owner;
    const char *value = fields->Find(buffer);
    if (value)
        return DirtySDK::TagFieldGetNumber(value, fallback);
    return fallback;
}

// FUNCTION: 0x00425E50
float TagFieldReader::FUN_00425E50(const char *key, float fallback)
{
    char buffer[128];
    _snprintf(buffer, 128, "%s%s%s", prefix, key, suffix);
    TxnPacket *fields = owner;
    const char *value = fields->Find(buffer);
    if (value)
        return static_cast<float>(atof(value));
    volatile float result = fallback;
    return result;
}

} // namespace Fesl
