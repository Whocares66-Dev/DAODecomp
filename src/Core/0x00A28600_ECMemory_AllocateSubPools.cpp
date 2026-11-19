// Candidate for 0x00A28600 ECMemory::AllocateSubPools. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECMemory {

bool __cdecl AllocateSubPools(int a, int b, void* idA, void* idB, void* extra);

}

// FUNCTION: 0x00A28600
bool __cdecl ECMemory::AllocateSubPools(int a, int b, void* idA, void* idB, void* extra)
{
    *(int*)idA = -1;
    *(int*)idB = -1;
    return true;
}
