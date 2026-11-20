struct FUN_009B3C50Class {
    int pad[0x65c / 4];
    unsigned char flags[0x1d];
    bool FUN_009B3C50(unsigned index);
};

// Tests a bit in the flag array at offset 0x65c.
// FUNCTION: 0x009B3C50
bool FUN_009B3C50Class::FUN_009B3C50(unsigned index)
{
    if (index <= 0xe4) {
    int byteIndex = (int)index >> 3;
    unsigned char mask = 1 << (index - byteIndex * 8);
    if (flags[byteIndex] & mask) return true;
    return false;
    }
    return false;
}


