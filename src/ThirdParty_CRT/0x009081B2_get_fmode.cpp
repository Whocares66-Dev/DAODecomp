extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
extern int DAT_00C3F9C0;

#pragma optimize("s", on)
// FUNCTION: 0x009081B2
int __cdecl _get_fmode(int* mode)
{
    if (!mode) {
        *_errno() = 22;
        _invalid_parameter(0, 0, 0, 0, 0);
        return 22;
    }
    *mode = DAT_00C3F9C0;
    return 0;
}

