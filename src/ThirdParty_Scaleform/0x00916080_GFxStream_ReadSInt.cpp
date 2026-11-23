#include "GFxStream.h"

// Reads a signed value of bitCount bits: the unsigned read, with the top bit copied into every higher bit.
// FUNCTION: 0x00916080
int GFxStream::ReadSInt(unsigned bitCount)
{
    int bits = (int)ReadUInt(bitCount);
    if (bits & (1 << (bitCount - 1)))
        bits |= -1 << bitCount;
    return bits;
}
