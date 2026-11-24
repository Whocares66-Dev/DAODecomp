#include <stdio.h>
#pragma pack(push, 1)
struct Buffer { char a; int b, c, d; short e; char f; };
#pragma pack(pop)

static struct {
    virtual void slot0();
    virtual void slot1(int, int, const char*);
    // Formats an integer and forwards it with two arguments to the second virtual method.
    // FUNCTION: 0x0041E5B0
    __declspec(noinline) void FUN_0041E5B0(int a, int b, int value) {
        Buffer buf = {0};
        sprintf((char*)&buf, "%d", value);
        slot1(a, b, (char*)&buf);
    }
} instance;
void emit(int a, int b, int c) { instance.FUN_0041E5B0(a, b, c); }
