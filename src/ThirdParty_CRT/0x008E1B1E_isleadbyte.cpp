// Candidate for 0x008E1B1E isleadbyte. Check: python tools/daocheck.py <this file>

// 0x008E1AE8 _isleadbyte_l: cdecl, two stack arguments
int __cdecl _isleadbyte_l(int _C, void* _Locale);

#pragma optimize("s", on)
// FUNCTION: 0x008E1B1E
int __cdecl isleadbyte(int _C)
{
    return _isleadbyte_l(_C, 0);
}
#pragma optimize("", on)
