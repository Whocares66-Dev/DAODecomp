void _raise_exc_ex(int, int, int, int, int, int, int);
#pragma optimize("sy", on)
// FUNCTION: 0x008FFA76
void _raise_exc(int a, int b, int c, int d, int e, int f)
{
    _raise_exc_ex(a, b, c, d, e, f, 0);
}
#pragma optimize("", on)
