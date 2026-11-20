extern int DAT_00C3EEF0;
extern int DAT_00C3EEFC;
int* _errno();
void _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned, unsigned long);

#pragma optimize("s", on)
// FUNCTION: 0x008EDBD9
int _get_winmajor(int* result)
{
    if (result == 0) {
        int* error = _errno();
        *error = 0x16;
        _invalid_parameter(0, 0, 0, 0, 0);
        return 0x16;
    }
    if (DAT_00C3EEF0 == 0) {
        int* error = _errno();
        *error = 0x16;
        _invalid_parameter(0, 0, 0, 0, 0);
        return 0x16;
    }
    *result = DAT_00C3EEFC;
    return 0;
}


