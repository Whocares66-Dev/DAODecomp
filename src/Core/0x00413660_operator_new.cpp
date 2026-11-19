// Candidate for 0x00413660 operator_new. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct ECMemory {
    static void* Allocate(unsigned int size, int flags);
};

// FUNCTION: 0x00413660
void* operator_new(unsigned int size)
{
    return ECMemory::Allocate(size, -1);
}
