// Candidate for 0x004136D0 ECMemory::AllocateSwapped. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECMemory {

void* Allocate(unsigned int size, int poolId);
void* __cdecl AllocateSwapped(int poolId, unsigned int size);

}

// FUNCTION: 0x004136D0
void* __cdecl ECMemory::AllocateSwapped(int poolId, unsigned int size)
{
    void* p = ECMemory::Allocate(size, poolId);
    return p;
}
