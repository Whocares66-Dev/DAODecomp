// Candidate for 0x004C0930 FUN_004C0930. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECMemory {
    void* __cdecl AllocateInPool(unsigned int size, int poolId, const wchar_t* file, int line);
}

// FUNCTION: 0x004C0930
void __stdcall FUN_004C0930(unsigned int size)
{
    ECMemory::AllocateInPool(size, 1, L"ECSTRINGALLOC", -1);
}
