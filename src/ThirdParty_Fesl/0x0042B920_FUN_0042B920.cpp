#include <stdio.h>
struct Target { void FUN_00424630(char* text, int a, int b); };
extern const char DAT_00AE1A84[];
struct FeslThing {
    int pad0[2];
    int pad08[16];
    Target* target;
    void FUN_0042B920(const char* a, int b, int c);
};
// FUNCTION: 0x0042B920
void FeslThing::FUN_0042B920(const char* a, int b, int c)
{
    int buffer[32];
    _snprintf((char*)buffer, 0x80, DAT_00AE1A84, (char*)this + 0x28, a, (char*)this + 8);
    target->FUN_00424630((char*)buffer, b, c);
}
