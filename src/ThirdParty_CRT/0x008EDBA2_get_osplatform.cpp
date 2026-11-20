extern "C" int* _errno();
extern "C" void _invalid_parameter(const wchar_t*, const wchar_t*, unsigned int, const wchar_t*, unsigned long);
extern int DAT_00C3EEF0;
#pragma optimize("s", on)
// FUNCTION: 0x008EDBA2
int _get_osplatform(int* result)
{
    if (!result) {
        *_errno() = 0x16;
        _invalid_parameter(0,0,0,0,0);
        return 0x16;
    }
    if (!DAT_00C3EEF0) {
        *_errno() = 0x16;
        _invalid_parameter(0,0,0,0,0);
        return 0x16;
    }
    *result = DAT_00C3EEF0;
    return 0;
}
