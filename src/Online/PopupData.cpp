#include "PopupData.h"
#include <windows.h>

// FUNCTION: 0x004745A0
PopupData::PopupData()
{
}

// FUNCTION: 0x00474630
PopupData::~PopupData()
{
}

// From src/Online/0x00474580_ATL_AtlThrowLastWin32.cpp
// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: all 26 bytes
// match except a trailing int3 at +0x1a that the original lacks (the original
// ends at the call). Best form: int hr; if (hr > 0) hr = (hr & 0xffff) |
// 0x80070000; AtlThrowImpl(hr); with __declspec(noreturn) on the AtlThrowImpl
// declaration (without it the epilogue pop ecx/ret is emitted instead). Same
// trailing-int3 issue as sibling 0x00474560 (noreturn callee/throw gives an
// int3 the original lacks), so likely a shared unsolved pattern for noreturn
// calls at function end. NAME: kernel32.dll!GetLastError reference is flagged
// WRONG by the checker only because the import is named GetLastError in
// windows.h; address is right.

namespace ATL
{

__declspec(noreturn) void __cdecl AtlThrowImpl(int hr);

// FUNCTION: 0x00474580
void __cdecl AtlThrowLastWin32(void)
{
    int hr;

    hr = GetLastError();
    if (hr > 0)
    {
        hr = (hr & 0xffff) | 0x80070000;
    }
    AtlThrowImpl(hr);
}

} // namespace ATL
