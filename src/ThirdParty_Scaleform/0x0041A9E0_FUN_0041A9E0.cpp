class GAllocator {
public:
    virtual void vfunction0();
    virtual void* Alloc(unsigned size);
    void* FUN_0041A9E0(unsigned size, unsigned alignment, unsigned offset);
};

// Allocates space with an aligned offset and stores the displacement before it.
// FUNCTION: 0x0041A9E0
void* GAllocator::FUN_0041A9E0(unsigned size, unsigned alignment, unsigned offset)
{
    if (!alignment) alignment = 4;
    unsigned extra = offset + 2;
    char* p = (char*)Alloc(size + extra + alignment - 1);
    if (!p) return 0;
    char* result = (char*)(((unsigned)(p + extra) + alignment - 1) & ~(alignment - 1)) - offset;
    *(unsigned short*)(result - 2) = (unsigned short)(result - p);
    return result;
}

