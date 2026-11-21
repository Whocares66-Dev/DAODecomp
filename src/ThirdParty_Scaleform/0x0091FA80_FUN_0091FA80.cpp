#include <string.h>
struct Entry { int unk0[3]; int refs; };
struct Store { Entry* FUN_00980310(const char*, int, unsigned); };
struct Owner { char unk0[0x22c]; Store store; };
// Interns a string and increments its reference count.
// FUNCTION: 0x0091FA80
Entry** __fastcall FUN_0091FA80(char** self, void*, Entry** out, const char* text) {
    Owner* owner = (Owner*)(*self + 0x10);
    int length = strlen(text);
    Entry* result = owner->store.FUN_00980310(text, length, 0);
    ++result->refs;
    *out = result;
    return out;
}
