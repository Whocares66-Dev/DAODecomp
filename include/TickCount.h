#pragma once
#include <windows.h>

// GetTickCount as the engine calls it: its call sites call 0x0041E870 directly (a body that only jumps through
// the kernel32 import, folded with Fesl::GlobalCriticalSection::GetTickCount), never through
// call dword ptr [__imp__GetTickCount@0], so it is declared here without dllimport.
extern "C" DWORD WINAPI GetTickCount(VOID);
