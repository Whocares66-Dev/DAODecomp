class GStandardAllocator {
public:
    void FUN_0041AC60(void* p, unsigned size, int flags);
    void vfunction6(void* p, unsigned size, int flags);
};

// FUNCTION: 0x0041B180
void GStandardAllocator::vfunction6(void* p, unsigned size, int flags)
{
    if (size == 0)
        size = 4;
    FUN_0041AC60(p, size, flags);
}
