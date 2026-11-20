#include <stdio.h>
#include <stdlib.h>
class TagFieldOwner { public: const char* FUN_0041FC40(const char* key); };
class FeslFields {
public:
    int pad0[2];
    char unk08[32];
    char unk28[32];
    TagFieldOwner* unk48;
    float FUN_00425E50(const char* key, float fallback);
};
// Formats a key, looks up its value, and converts it to a float.
// FUNCTION: 0x00425E50
float FeslFields::FUN_00425E50(const char* key, float fallback) {
    int storage[32];
    char* buffer = (char*)storage;
    _snprintf(buffer, 128, "%s%s%s", unk28, key, unk08);
    TagFieldOwner* owner = unk48;
    const char* value = owner->FUN_0041FC40(buffer);
    if (value) return (float)atof(value);
    volatile float result = fallback;
    return result;
}


