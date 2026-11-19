#include <string.h>
struct Bits4 {
    unsigned int a, b, c, d;
};

class RoomMask {
public:
    static Bits4 __stdcall FromIndex(int index);
    void SetOwn(int index);
    Bits4 vis;
    Bits4 own;
};

// FUNCTION: 0x0067B890
void RoomMask::SetOwn(int index)
{
    memset(this, 0, sizeof(RoomMask));
    vis = FromIndex(index);
    if (index != -1) {
        own.a |= vis.a;
        own.b |= vis.b;
        own.c |= vis.c;
        own.d |= vis.d;
    }
}
