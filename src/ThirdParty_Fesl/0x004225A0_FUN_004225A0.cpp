#include <stdio.h>
namespace DirtySDK { int TagFieldGetNumber(int field, int def); }
struct TagFieldOwner { int FUN_0041FC40(const char*); };
struct TagHolder {
    char pad0[8];
    char suffix[0x20];
    char prefix[0x20];
    TagFieldOwner* owner;
    bool FUN_004225A0(const char* key, char def, char raw);
};
// Looks up a prefixed tag field and converts its numeric value or default to bool.
// FUNCTION: 0x004225A0
bool TagHolder::FUN_004225A0(const char* key, char def, char raw)
{
    int buf[32];
    if (!raw) _snprintf((char*)buf, 0x80, "%s%s%s", prefix, key, suffix);
    const char& first = raw ? *key : *(const char*)buf;
    TagFieldOwner* target = owner;
    int fallback = def != 0;
    int f = target->FUN_0041FC40(&first);
    int result = f ? DirtySDK::TagFieldGetNumber(f, fallback) : fallback;
    return result != 0;
}
