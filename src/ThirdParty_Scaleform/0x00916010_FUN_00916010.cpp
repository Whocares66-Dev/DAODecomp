#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct FUN_00916630_Stream {
    char pad0[0x14];
    union {
        unsigned short bitBuffer;
        struct { unsigned char value, bitsLeft; };
    };
    char pad16[0x12];
    int cursor;
    int end;
    int pad30;
    unsigned char* base;

    void FUN_00915D20();
    unsigned int FUN_00916010();
};
// Reads one bit from the buffered byte stream.
// FUNCTION: 0x00916010
unsigned int FUN_00916630_Stream::FUN_00916010() {
    if (bitsLeft == 0) {
        bitsLeft = 0;
        if (end - cursor < 1) FUN_00915D20();
        unsigned char b = base[cursor];
        ++cursor;
        unsigned int result = b >> 7;
        b &= (unsigned char)(127 + (result << 7));
        _ReadWriteBarrier();
        b &= 0x7f;
        _ReadWriteBarrier();
        bitsLeft = 7;
        value = b;
        return result;
    }
    unsigned char bit8 = (unsigned char)(bitsLeft - 1);
    unsigned int bit = bit8;
    bitsLeft = bit8;
    unsigned int mask = 1;
    unsigned int result = value >> bit;
    mask <<= bit;
    unsigned char masked = (unsigned char)mask;
    masked -= 1;
    masked = (unsigned char)(bitBuffer & masked);
    value = masked;
    return result;
}
