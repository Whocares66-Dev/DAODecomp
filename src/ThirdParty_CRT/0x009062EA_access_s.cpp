#include <windows.h>
extern "C" int* __cdecl _errno();
extern "C" unsigned long* __cdecl __doserrno();
extern "C" void __cdecl _dosmaperr(unsigned long);
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
#pragma optimize("s", on)
// FUNCTION: 0x009062EA
int __cdecl _access_s(const char* filename, int mode)
{
    if (!filename) {

        *__doserrno() = 0;
        *_errno() = 22;
        _invalid_parameter(0, 0, 0, 0, 0);
        return 22;
    }
    if (mode & ~6) { *__doserrno() = 0; *_errno() = 22; _invalid_parameter(0,0,0,0,0); return 22; }
    DWORD attributes = GetFileAttributesA(filename);
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        _dosmaperr(GetLastError());
        return *_errno();
    } else {
        if ((attributes & FILE_ATTRIBUTE_DIRECTORY) || !(attributes & FILE_ATTRIBUTE_READONLY) || !(mode & 2))
            return 0;
        *__doserrno() = 5;
        *_errno() = 13;
    }
    return *_errno();
}



