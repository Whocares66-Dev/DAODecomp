#include <windows.h>
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#pragma inline_depth(0)

// FUNCTION: 0x004796B0
bool __stdcall OpenWebPage(std::wstring url)
{
    if (((ECBase::ECString*)&url)->Find(L"http", 0) >= 0) {
        const wchar_t* file = url._Myres >= 8
            ? url.heap
            : url.buffer;
        if ((unsigned)ShellExecuteW(0, L"open", file, 0, 0, 5) > 0x20) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}
