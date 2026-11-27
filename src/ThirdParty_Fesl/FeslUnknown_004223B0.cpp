#include "Fesl/FeslUnknown_004223B0.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>

namespace Fesl {

static __forceinline bool ReadExceptionName(FeslUnknown_0041F960* owner, const char* key,
                                              char* name, int size)
{
    unsigned char* value = owner->FUN_0041FC40(key);
    if (value) {
        DirtySDK::TagFieldGetString(value, reinterpret_cast<unsigned char*>(name), size,
                                    reinterpret_cast<unsigned char*>(""));
        return true;
    }
    name[0] = 0;
    return false;
}

// FUNCTION: 0x004223B0
bool FeslUnknown_004223B0::FUN_004223B0(char* name, int size, int* error)
{
    int storage[16];
    char* key = reinterpret_cast<char*>(storage);
    sprintf(key, "exceptions.%d.name", index);
    if (ReadExceptionName(owner, key, name, size)) {
        sprintf(key, "exceptions.%d.errorCode", index);
        const char* code = reinterpret_cast<const char*>(owner->FUN_0041FC40(key));
        *error = code ? DirtySDK::TagFieldGetNumber(code, -1) : -1;
        ++index;
        return true;
    }
    index = 0;
    return false;
}

} // namespace Fesl
