#include <stdio.h>
namespace DirtySDK { void TagFieldGetString(int, char*, int, const char*); }
struct TagFieldOwner { int pad[0x12]; int FUN_0041FC40(const char*); };
struct FeslTagReader {
    char pad0[8];
    char suffix[0x20];
    char prefix[0x20];
    TagFieldOwner* owner;
    bool FUN_00422500(const char* key, char* out, int size, bool raw);
};

// Looks up a tag by key (optionally prefixed/suffixed) and copies its string value to out, or clears out.
// FUNCTION: 0x00422500
bool FeslTagReader::FUN_00422500(const char* key, char* out, int size, bool raw)
{
    int buf[32];
    if (!raw)
        _snprintf((char*)buf, 128, "%s%s%s", prefix, key, suffix);
    int f = owner->FUN_0041FC40(raw ? key : (const char*)buf);
    if (f != 0) {
        DirtySDK::TagFieldGetString(f, out, size, "");
        return true;
    }
    *out = 0;
    return false;
}
