class GSysAllocBase {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void* Realloc(void* ptr, unsigned int newSize);
};

extern GSysAllocBase* g_pGMemoryHeap;

class GMemory {
public:
    static void* __stdcall Realloc(void* ptr, unsigned int newSize);
};

// FUNCTION: 0x00419230
void* __stdcall GMemory::Realloc(void* ptr, unsigned int newSize)
{
    return g_pGMemoryHeap->Realloc(ptr, newSize);
}
