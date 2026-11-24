#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

namespace ECMemory {
}

// FUNCTION: 0x005BE200
void F_CALLBACK FMODMemoryFreeCallback(void* ptr, FMOD_MEMORY_TYPE type) {
    ::operator delete(ptr);
}
