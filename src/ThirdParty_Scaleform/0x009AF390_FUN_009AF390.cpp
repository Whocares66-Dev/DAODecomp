// Computes an aligned size from two counts and an optional overhead.
// FUNCTION: 0x009AF390
int FUN_009AF390(int a, int b, int c)
{
    return (((c ? 0x26 : 0x1a) + a * 8 + 7) & ~3) + b * 4;
}
