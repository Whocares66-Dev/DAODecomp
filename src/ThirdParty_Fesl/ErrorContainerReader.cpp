// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/ErrorContainerReader.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>

namespace Fesl
{
static __forceinline bool ReadErrorField(TxnPacket *owner, const char *key, char *out, int size)
{
    unsigned char *value = owner->FUN_0041FC40(key);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, reinterpret_cast<unsigned char *>(out), size, (unsigned char *)"");
        return true;
    }
    *out = 0;
    return false;
}

static __forceinline int ReadErrorCode(TxnPacket *owner, const char *key)
{
    const char *value = reinterpret_cast<const char *>(owner->FUN_0041FC40(key));
    return value ? DirtySDK::TagFieldGetNumber(value, -1) : -1;
}

// FUNCTION: 0x00421970
bool ErrorContainerReader::FUN_00421970(char *name, int *error, int size)
{
    int storage[16];
    char *key = reinterpret_cast<char *>(storage);
    sprintf(key, "errorContainer.%d.fieldName", index);
    if (ReadErrorField(owner, key, name, size))
    {
        sprintf(key, "errorContainer.%d.fieldError", index);
        *error = ReadErrorCode(owner, key);
        ++index;
        return true;
    }
    index = 0;
    return false;
}
} // namespace Fesl
