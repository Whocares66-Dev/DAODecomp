// Candidate for 0x00416D80 FUN_00416D80. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GMemory {
    void* __stdcall Alloc(unsigned int size);
}

// FUNCTION: 0x00416D80
void* FUN_00416D80(unsigned int size)
{
    unsigned int* p = (unsigned int*)GMemory::Alloc(size);
    if (p != 0) {
        p[1] = 0x56471e89;
        p[2] = 0x9fe1234a;
    }
    return p;
}
