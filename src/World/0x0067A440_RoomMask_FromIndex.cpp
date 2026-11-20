#include <string.h>
struct Bits4 {
    unsigned int a, b, c, d;
};

class RoomMask {
public:
    static Bits4* __stdcall FromIndex(Bits4* out, int index);
    void SetOwn(int index);
    Bits4 vis;
    Bits4 own;
};

// FUNCTION: 0x0067A440
Bits4* __stdcall RoomMask::FromIndex(Bits4* out, int index)
{
    memset(out, 0, sizeof(Bits4));
    if (index != -1 && index < 0x80) {
        for (int base = 0; base < 0x80; base += 0x40) {
            if (index < base + 0x40) {
                ((unsigned __int64*)out)[base / 64] = 1ULL << (index - base);
                return out;
            }
        }
    }
    memset(out, 0, sizeof(Bits4));
    return out;
}
