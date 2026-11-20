int __cdecl _mbsicmp_l(const unsigned char*, const unsigned char*, void*);
#pragma optimize("s", on)
// FUNCTION: 0x00905B73
int __cdecl _mbsicmp(const unsigned char* first, const unsigned char* second)
{
    return _mbsicmp_l(first, second, 0);
}
