#include <stddef.h>

void* __cdecl memset(void* dst, int value, size_t count);

class GStandardBlockAllocator {
public:
    virtual ~GStandardBlockAllocator();
    GStandardBlockAllocator();
    int unk4;
    int data[16];
};

// FUNCTION: 0x0041B2F0
GStandardBlockAllocator::GStandardBlockAllocator() {
    memset(&data[0], 0, 0x40);
}
