int __cdecl iswctype(int c, int mask);
#pragma optimize("s", on)
// FUNCTION: 0x008E1B3D
int __cdecl isdigit(int c)
{
    return iswctype(c, 4);
}
#pragma optimize("", on)
