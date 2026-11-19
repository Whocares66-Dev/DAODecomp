// Candidate for 0x005BE1E0 FMODMemoryReallocCallback. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ECMemory {
public:
    static void* __cdecl ReallocateOrAllocate(void* ptr, unsigned int size);
};

// FUNCTION: 0x005BE1E0
void* __stdcall FMODMemoryReallocCallback(void* ptr, unsigned int size, int type)
{
    return ECMemory::ReallocateOrAllocate(ptr, size);
}
