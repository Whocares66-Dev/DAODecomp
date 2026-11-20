#include <string.h>
struct FeslBufferOwner {
    char pad0[4]; char text[128]; int pad84; int unk88; int unk8C;
    void Set(const char*, int, int);
};
// FUNCTION: 0x004255D0
void FeslBufferOwner::Set(const char* source, int a, int b)
{
    if (text[0] == 0) {
        if (source == 0) text[0] = 0;
        else strncpy(text, source, 0x80);
    }
    if ((unk88 | unk8C) == 0) { unk88 = a; unk8C = b; }
}
