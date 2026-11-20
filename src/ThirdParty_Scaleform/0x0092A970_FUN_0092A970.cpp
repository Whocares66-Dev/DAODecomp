// Returns 1 if the double is a NaN (exponent all ones, mantissa nonzero), else 0.

// FUNCTION: 0x0092A970
int FUN_0092A970(double x)
{
    union { double d; __int64 q; } u;
    u.d = x;
    if ((u.q & 0x7ff0000000000000LL) == 0x7ff0000000000000LL && (u.q & 0xfffffffffffffLL) != 0)
        return 1;
    return 0;
}
