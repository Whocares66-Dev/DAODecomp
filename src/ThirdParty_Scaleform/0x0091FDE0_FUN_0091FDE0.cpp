// Returns whether the double has an all-ones exponent (infinity or NaN).
// FUNCTION: 0x0091FDE0
int FUN_0091FDE0(double value)
{
    union DoubleBits { double value; unsigned __int64 u; } bits;
    bits.value = value;
    if ((bits.u & 0x7ff0000000000000ui64) == 0x7ff0000000000000ui64) return 1;
    return 0;
}
