// Candidate for 0x008FC47A __get_sigabrt. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

typedef void (__cdecl *_PHNDLR)(int);

extern unsigned int _sigabrt;
unsigned int __cdecl _decode_pointer(unsigned int);

#pragma optimize("s", on)

// FUNCTION: 0x008FC47A
_PHNDLR __cdecl __get_sigabrt(void)
{
    return (_PHNDLR)_decode_pointer(_sigabrt);
}

#pragma optimize("", on)
