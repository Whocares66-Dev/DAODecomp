#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

namespace ECMemory {
    void operator_delete(void* p);
}

// FUNCTION: 0x005BE200
void F_CALLBACK FMODMemoryFreeCallback(void* ptr, FMOD_MEMORY_TYPE type) {
    ECMemory::operator_delete(ptr);
}
