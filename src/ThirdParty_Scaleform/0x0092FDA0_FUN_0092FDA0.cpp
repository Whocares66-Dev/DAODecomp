// FUNCTION: 0x0092FDA0
int FUN_0092FDA0(double value)
{
    union Bits {
        double value;
        struct { unsigned low, high; } part;
    } bits;
    bits.value = value;
    if (bits.part.low == 0 && bits.part.high == 0xfff00000)
        return 1;
    return 0;
}
