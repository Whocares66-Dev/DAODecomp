#include <stdio.h>

extern "C" wint_t __cdecl fputwc(wchar_t ch, FILE* file);

namespace std {
bool __cdecl _Fputc(unsigned short ch, void* file)
{
    wint_t result = fputwc(ch, (FILE*)file);
    return result != 0xffff;
}
}
// FUNCTION: 0x00573D00 std::_Fputc
