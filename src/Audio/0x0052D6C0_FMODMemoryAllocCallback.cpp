// Candidate for 0x0052D6C0 FMODMemoryAllocCallback. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

void* operator new(unsigned int size);

// FUNCTION: 0x0052D6C0
void* __stdcall FMODMemoryAllocCallback(unsigned int size, int type)
{
    return operator new(size);
}
