#include <stdio.h>
#pragma pack(push, 1)
struct Buffer { char a; int b, c, d; short e; char f; };
#pragma pack(pop)
static struct {
    virtual void slot0();
    virtual void slot1(int, int, const char*);
    // Formats a float and forwards it through the second virtual slot.
    // FUNCTION: 0x0041E610
    void FUN_0041E610(int a, int b, float value) {
        Buffer buffer = {0};
        sprintf((char*)&buffer, "%f", value);
        slot1(a, b, (char*)&buffer);
    }
} object;
void invoke(int a, int b, float c) { object.FUN_0041E610(a, b, c); }
