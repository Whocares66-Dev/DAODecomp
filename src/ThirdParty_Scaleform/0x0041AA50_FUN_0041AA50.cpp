#include <windows.h>

class GStandardBlockAllocator {
public:
    void Free(void* block);
};

// FUNCTION: 0x0041AA50
void GStandardBlockAllocator::Free(void* block)
{
    VirtualFree(block, 0, MEM_RELEASE);
}
