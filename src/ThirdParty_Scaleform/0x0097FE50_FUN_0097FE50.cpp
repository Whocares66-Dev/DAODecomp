class GSysAllocBase {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void Free(void* ptr);
};

extern GSysAllocBase* g_pGMemoryHeap;

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

// Stand-in for the owner of a free list: head pointer at +0xc. Blocks smaller than 12 bytes are pushed onto the list; larger ones go back to GMemory.
class FreeListOwner {
public:
    char pad0[0xc];
    void* freeHead;
    void FUN_0097FE50(void* block, unsigned size);
};

// FUNCTION: 0x0097FE50
void FreeListOwner::FUN_0097FE50(void* block, unsigned size)
{
    if (size < 0xc) {
        *(void**)block = freeHead;
        freeHead = block;
        return;
    }
    GMemory::Free(block);
}
