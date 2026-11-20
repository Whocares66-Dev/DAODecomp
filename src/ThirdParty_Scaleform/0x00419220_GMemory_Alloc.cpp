class GSysAllocBase {
public:
    virtual void vfn0();
    virtual void* Alloc(unsigned int size);
};
extern GSysAllocBase* g_pGMemoryHeap;
class GMemory {
public:
    static void* __stdcall Alloc(unsigned int size);
};
// FUNCTION: 0x00419220
void* __stdcall GMemory::Alloc(unsigned int size)
{
    return g_pGMemoryHeap->Alloc(size);
}
