// zlib zutil.c: the allocator hooks (zcalloc, zcfree) over the engine allocator.
// Candidate for 0x00A6E230 FUN_00A6E230. Check: python tools/daocheck.py <this
// file> Put the declarations it needs above (classes, callees, globals), then
// the function.

// From src/ThirdParty_zlib/0x00A6E230_FUN_00A6E230.cpp
// FUNCTION: 0x00A6E230
void *FUN_00A6E230(int unused, int count, int width)
{
    return ::operator new(count * width * 2);
}

namespace ECMemory
{
void __cdecl Free(void *p);
}

// From src/ThirdParty_zlib/0x00A6E250_FUN_00A6E250.cpp
// FUNCTION: 0x00A6E250
void __cdecl FUN_00A6E250(void *unknown, void *p)
{
    ECMemory::Free(p);
}
