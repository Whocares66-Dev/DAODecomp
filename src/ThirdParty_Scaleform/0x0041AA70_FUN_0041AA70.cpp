#include <windows.h>

class GStandardBlockAllocator {
public:
    void* Allocate(unsigned int size);
};

// FUNCTION: 0x0041AA70
void* GStandardBlockAllocator::Allocate(unsigned int size) {
    return VirtualAlloc(0, size, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
}
