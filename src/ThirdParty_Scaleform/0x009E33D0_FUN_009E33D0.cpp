// Candidate for 0x009E33D0 FUN_009E33D0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GMemory { void __stdcall Free(void* ptr); }

// FUNCTION: 0x009E33D0
void __fastcall FUN_009E33D0(void* param_1)
{
    void* p = *(void**)((char*)param_1 + 8);
    if (p)
        GMemory::Free(p);
}
