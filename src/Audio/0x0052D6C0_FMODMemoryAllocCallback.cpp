#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

// FUNCTION: 0x0052D6C0
void* F_CALLBACK FMODMemoryAllocCallback(unsigned int size, FMOD_MEMORY_TYPE type)
{
    return ::operator new(size);
}
