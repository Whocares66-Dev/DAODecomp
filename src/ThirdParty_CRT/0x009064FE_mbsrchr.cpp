// Candidate for 0x009064FE _mbsrchr. Check: python tools/daocheck.py <this file>

unsigned char* __cdecl _mbsrchr_l(unsigned char* _Str, unsigned int _Ch, void* _Locale);

#pragma optimize("s", on)
// FUNCTION: 0x009064FE
unsigned char* __cdecl _mbsrchr(unsigned char* _Str, unsigned int _Ch)
{
    return _mbsrchr_l(_Str, _Ch, 0);
}
#pragma optimize("", on)
