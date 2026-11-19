// FUNCTION: 0x00694FE0
int __stdcall BlendLength(int lengthMs, float x)
{
    int v = 0x14;
    if ((-2.0 > x + 9.999999974752427e-07 || !(x - 9.999999974752427e-07 <= -2.0))
        && !(x + 9.999999974752427e-07 < -3.0)
        && (x - 9.999999974752427e-07 <= -3.0))
    {
        v = 5;
    }
    return (v * lengthMs) / 100;
}
