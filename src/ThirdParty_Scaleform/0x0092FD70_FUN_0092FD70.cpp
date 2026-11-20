// FUNCTION: 0x0092FD70
int FUN_0092FD70(double value)
{
    union Bits {
        double value;
        struct { unsigned low, high; } part;
    } bits;
    bits.value = value;
    if (bits.part.low == 0 && bits.part.high == 0x7ff00000)
        return 1;
    return 0;
}
