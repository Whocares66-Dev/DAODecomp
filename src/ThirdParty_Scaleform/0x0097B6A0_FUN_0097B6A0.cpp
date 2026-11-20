// Counts the set bits in a 32-bit value.
// FUNCTION: 0x0097B6A0
unsigned FUN_0097B6A0(unsigned value)
{
    unsigned x = ((value >> 1) & 0x55555555) + (value & 0x55555555);
    x = ((x >> 2) & 0x33333333) + (x & 0x33333333);
    x = ((x >> 4) & 0x0f0f0f0f) + (x & 0x0f0f0f0f);
    return x % 255;
}


