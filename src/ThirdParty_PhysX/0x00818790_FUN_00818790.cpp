struct NxUserAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Alloc_C(unsigned int size);
    virtual void FUN_00818790(unsigned int size, unsigned int unused);
};

// FUNCTION: 0x00818790
void NxUserAllocator::FUN_00818790(unsigned int size, unsigned int unused)
{
    Alloc_C(size);
}
