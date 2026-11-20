#include <windows.h>

// Closes and clears the handle at offset 0x24 when present.
// FUNCTION: 0x00418630
void __fastcall FUN_00418630(char* object)
{
    HANDLE* handle = reinterpret_cast<HANDLE*>(object + 0x24);
    if (*handle) {
        CloseHandle(*handle);
        *handle = 0;
    }
}
