#pragma optimize("s", on)
int __cdecl iswctype(unsigned int c, int mask);
// FUNCTION: 0x008E1B5C
int __cdecl _iswspace(unsigned int c) { return iswctype(c, 8); }
#pragma optimize("", on)
