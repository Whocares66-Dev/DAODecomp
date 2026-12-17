// zlib zutil.c: the allocator hooks (zcalloc, zcfree) over the engine allocator.

// FUNCTION: 0x00A6E230
void *zcalloc(int unused, int count, int width)
{
    return ::operator new(count * width * 2);
}

namespace ECMemory
{
void __cdecl Free(void *p);
}

// FUNCTION: 0x00A6E250
void __cdecl zcfree(void *unknown, void *p)
{
    ECMemory::Free(p);
}
