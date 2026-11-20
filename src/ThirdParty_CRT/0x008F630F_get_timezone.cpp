#pragma optimize("s", on)
// Candidate for 0x008F630F _get_timezone. Check: python tools/daocheck.py <this file>

// Stand-ins for the CRT's own declarations.
extern long DAT_00C16298;                       // _timezone, no name in the address library
int* __cdecl _errno();
void __cdecl _invalid_parameter(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
typedef int errno_t;

// FUNCTION: 0x008F630F
errno_t __cdecl _get_timezone(long* _Timezone)
{
    unsigned int zero = 0;
    if (_Timezone == (long*)zero) {
        *_errno() = 0x16;
        _invalid_parameter(zero, zero, zero, zero, zero);
        return 0x16;
    }
    *_Timezone = DAT_00C16298;
    return 0;
}

