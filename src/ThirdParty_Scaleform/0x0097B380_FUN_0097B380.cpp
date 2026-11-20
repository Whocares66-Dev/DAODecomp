#include <math.h>
class GFxASCharacter {
public:
    char pad0[0x40];
    float x;
    float y;
    char pad1[0x8c - 0x48];
    unsigned short flags;
    void vfunction2();
};

// FUNCTION: 0x0097B380
void GFxASCharacter::vfunction2() {
    if (fabsf(x) < 0.0010000000474974513f && fabsf(y) < 1.0f)
        flags |= 2;
    else
        flags &= 0xfffd;
}
