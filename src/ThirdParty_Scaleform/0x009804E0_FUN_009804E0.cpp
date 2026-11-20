#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
int** __fastcall FUN_0090F280(int**);
void FUN_0090F7A0();
void FUN_009803E0();

// Converts a wide string and looks up its bytes, then releases the temporary.
// FUNCTION: 0x009804E0
int __fastcall FUN_009804E0(void* self, void*, const wchar_t* text)
{
    int* data;
    FUN_0090F280(&data);
    ((void (__thiscall *)(int**, const wchar_t*))FUN_0090F7A0)(&data, text);
    unsigned length = *data & 0x7fffffff;
    const char* bytes = (const char*)(data + 3);
    int result = ((int (__thiscall *)(void*, const char*, unsigned))FUN_009803E0)(self, bytes, length);
    int* p = data;
    if (InterlockedExchangeAdd((LONG*)(p + 2), -1) - 1 == 0)
        GMemory::Free(p);
    return result;
}


