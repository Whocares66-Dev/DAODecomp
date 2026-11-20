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

// FUNCTION: 0x00419240
void __stdcall GMemory::Free(void* ptr)
{
    g_pGMemoryHeap->Free(ptr);
}
