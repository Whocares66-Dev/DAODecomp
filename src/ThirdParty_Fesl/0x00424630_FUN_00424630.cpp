#include <stdio.h>
namespace DirtySDK { void __cdecl TagFieldGetString(int, char*, int, const char*); }
class TagFieldOwner {
public:
    int FUN_0041FC40(const char* key);
    __int64 FUN_00424630(const char* key, __int64 value);
};
// Reads a 64-bit value from a tag, retaining the default if absent.
// FUNCTION: 0x00424630
__int64 TagFieldOwner::FUN_00424630(const char* key, __int64 value) {
    __int64 result = value;
    int text[16];
    int tag = FUN_0041FC40(key);
    if (tag) {
        DirtySDK::TagFieldGetString(tag, (char*)text, 64, "");
        sscanf((char*)text, "%I64d", &result);
    }
    return result;
}

