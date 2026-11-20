// Returns the number of bytes needed to encode a value in the extended UTF-8 format.
// FUNCTION: 0x0090E750
int __stdcall FUN_0090E750(unsigned int value)
{
    if (value <= 0x7f) return 1;
    if (value <= 0x7ff) return 2;
    if (value <= 0xffff) return 3;
    if (value <= 0x1fffff) return 4;
    if (value <= 0x3ffffff) return 5;
    return value <= 0x7fffffff ? 6 : 0;
}


