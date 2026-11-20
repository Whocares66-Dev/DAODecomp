#pragma optimize("s", on)
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
extern int DAT_00C162A0;
typedef int errno_t;

// FUNCTION: 0x008F62DB
errno_t __cdecl _get_dstbias(long* out)
{
    if (out == 0) {
        *_errno() = 0x16;
        _invalid_parameter(0, 0, 0, 0, 0);
        return 0x16;
    }
    *out = DAT_00C162A0;
    return 0;
}

