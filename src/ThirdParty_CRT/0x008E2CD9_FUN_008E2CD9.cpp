typedef struct _iobuf FILE;
int* __cdecl _errno();
void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned, unsigned long);
FILE* __cdecl _fsopen(const char*, const char*, int);
#pragma optimize("s", on)
// Opens a stream and returns its error code through the CRT convention.
// FUNCTION: 0x008E2CD9
int FUN_008E2CD9(FILE** file, const char* filename, const char* mode)
{
    if (!file) {
        int* error = _errno();
        *error = 22;
        _invalid_parameter(0, 0, 0, 0, 0);
        return 22;
    }
    FILE* stream = _fsopen(filename, mode, 128);
    *file = stream;
    if (stream) return 0;
    return *_errno();
}
