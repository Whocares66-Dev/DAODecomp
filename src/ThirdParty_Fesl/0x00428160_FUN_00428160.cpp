// Candidate for 0x00428160 FUN_00428160. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.
#include <string.h>

// FUNCTION: 0x00428160
struct FeslThing {
    int pad[0xd0 / 4];
    char text[0x40];
    int pad110;
    int value;
    void Set(char* source, int v);
};

void FeslThing::Set(char* source, int v)
{
    strncpy(text, source, 0x40);
    value = v;
}
