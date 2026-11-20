// Candidate for 0x0090642B _mbschr. Check: python tools/daocheck.py <this file>

unsigned char * __cdecl _mbschr_l(const unsigned char * _Str, unsigned int _Ch, int _Locale);

#pragma optimize("s", on)
// FUNCTION: 0x0090642B
unsigned char * __cdecl _mbschr(const unsigned char * _Str, unsigned int _Ch)
{
    return _mbschr_l(_Str, _Ch, 0);
}
#pragma optimize("", on)
