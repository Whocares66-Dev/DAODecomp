#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

class ECMemory {
public:
    static void* __cdecl ReallocateOrAllocate(void* ptr, unsigned int size);
};

// FUNCTION: 0x005BE1E0
void* F_CALLBACK FMODMemoryReallocCallback(void* ptr, unsigned int size, FMOD_MEMORY_TYPE type)
{
    return ECMemory::ReallocateOrAllocate(ptr, size);
}
