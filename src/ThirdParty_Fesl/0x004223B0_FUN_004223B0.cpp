#include <stdio.h>
struct TagFieldOwner { int FUN_0041FC40(const char*); };
struct ExceptionIterator { TagFieldOwner* owner; int index; };
namespace DirtySDK { int TagFieldGetString(int, char*, int, const char*); int TagFieldGetNumber(int, int); }
__forceinline bool ReadString(TagFieldOwner* owner, const char* key, char* out, int length) {
    int value = owner->FUN_0041FC40(key);
    if (value) { DirtySDK::TagFieldGetString(value, out, length, ""); return true; }
    out[0] = 0;
    return false;
}
__forceinline int ReadNumber(TagFieldOwner* owner, const char* key, int def) {
    int value = owner->FUN_0041FC40(key);
    return value ? DirtySDK::TagFieldGetNumber(value, def) : def;
}
// Reads the next exception name and error code, resetting the index when the name is missing.
// FUNCTION: 0x004223B0
bool __fastcall FUN_004223B0(ExceptionIterator* self, void*, char* name, int size, int* error)
{
    int storage[16];
    char* buf = (char*)storage;
    sprintf(buf, "exceptions.%d.name", self->index);
    if (ReadString(self->owner, buf, name, size)) {
        sprintf(buf, "exceptions.%d.errorCode", self->index);
        *error = ReadNumber(self->owner, buf, -1);
        ++self->index;
        return true;
    }
    self->index = 0;
    return false;
}

