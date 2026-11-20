#include <stddef.h>
#include <string.h>
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
struct FUN_009804B0Receiver { int FUN_009804B0(const char*); };
struct Result { int pad[3]; int refs; };
struct Owner { char pad[0x23c]; FUN_009804B0Receiver names; };
struct FUN_0094E0C0Receiver {
    char pad[0x9d4]; Owner* owner; char pad2[0x18]; unsigned counter;
    Result** FUN_0094E0C0(Result** out);
};
// Generates an instance name and returns its reference-counted entry.
// FUNCTION: 0x0094E0C0
Result** FUN_0094E0C0Receiver::FUN_0094E0C0(Result** out) {
    unsigned n = ++counter;
    char name[48] = {0};
    FUN_0090B0D0(name, 48, "instance%u", n);
    Owner* p = owner;
    *out = (Result*)p->names.FUN_009804B0(name);
    ++(*out)->refs;
    return out;
}

