// 0x008F5974 _mbctolower_l: cdecl, two stack arguments
int __cdecl _mbctolower_l(int _C, void* _Locale);

#pragma optimize("s", on)
// FUNCTION: 0x008F5A18
int __cdecl _mbctolower(int _C)
{
    return _mbctolower_l(_C, 0);
}
#pragma optimize("", on)
