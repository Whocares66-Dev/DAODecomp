// Forwards the last three of five arguments to the allocator's virtual slot 1
// (mallocDEBUG).
struct NxUserAllocator
{
    virtual void *vfunction0(int a, int b, int c);
    virtual void *mallocDEBUG(int a, int b, int c);
    void *vfunction1(int p1, int p2, int p3, int p4, int p5);
};

// FUNCTION: 0x00818770
void *NxUserAllocator::vfunction1(int p1, int p2, int p3, int p4, int p5)
{
    return mallocDEBUG(p1, p2, p3);
}
