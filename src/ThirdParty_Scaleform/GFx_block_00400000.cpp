// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GThreads.h"
#include "gfx/GMatrix2D.h"

// The Scaleform headers export their API (GEXPORT is __declspec(dllexport) in a
// Win32 build that is not a static library; the exe's export table lists these),
// so every unit that includes them emits the exported inline members and the
// default constructor closures of exported constructors with default arguments.
// FUNCTION: 0x00401D50 GEvent::`default constructor closure'
// FUNCTION: 0x00401D70 GThread::`default constructor closure'
// FUNCTION: 0x00402AB0 GMatrix2D::Swap
