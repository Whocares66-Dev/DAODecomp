int __cdecl _mbsnbcmp_l(unsigned char* str1, unsigned char* str2, unsigned int maxCount, void* locale);

#pragma optimize("s", on)
// FUNCTION: 0x00905CEF
int __cdecl _mbsnbcmp(unsigned char* str1, unsigned char* str2, unsigned int maxCount)
{
    return _mbsnbcmp_l(str1, str2, maxCount, 0);
}
#pragma optimize("", on)
