#include <stddef.h>

struct FUN_009E48F0_Source {
    unsigned int count;
    unsigned int size;
    void* data;
};

struct FUN_009E48F0_Target {
    unsigned int count;
    unsigned int size;
    void* data;
    FUN_009E48F0_Target& operator=(const FUN_009E48F0_Source& other);
};

namespace GMemory {
    void* __stdcall Alloc(unsigned int size);
}
void* __cdecl memcpy(void* dst, const void* src, size_t count);

// FUNCTION: 0x009E48F0
FUN_009E48F0_Target& FUN_009E48F0_Target::operator=(const FUN_009E48F0_Source& other) {
    count = other.count;
    size = other.size;
    data = size ? GMemory::Alloc(size) : 0;
    if (count != 0)
        memcpy(data, other.data, count);
    return *this;
}
