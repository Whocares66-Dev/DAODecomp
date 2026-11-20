class GAllocator {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void Free(void*);
    void FUN_0041AA30(void* p);
};

// Frees the allocation underlying an aligned pointer.
// FUNCTION: 0x0041AA30
void GAllocator::FUN_0041AA30(void* p)
{
    if (p)
        Free((char*)p - *(unsigned short*)((char*)p - 2));
}
