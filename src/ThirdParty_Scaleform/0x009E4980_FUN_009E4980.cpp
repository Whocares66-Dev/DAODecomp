#include <string.h>

struct GMemory {
    static void* __stdcall Alloc(unsigned int size);
    static void __stdcall Free(void* ptr);
};

// Copy-assigns a growable array of 4-byte elements: {size, capacity, data}.
struct GArrayU32 {
    unsigned int size;
    unsigned int capacity;
    unsigned int* data;
    GArrayU32& operator=(const GArrayU32& other);
};

// FUNCTION: 0x009E4980
GArrayU32& GArrayU32::operator=(const GArrayU32& other)
{
    if (&other != this) {
        unsigned int n = other.capacity;
        size = 0;
        if (n > capacity) {
            if (data) GMemory::Free(data);
            capacity = n;
            data = n ? (unsigned int*)GMemory::Alloc(n * 4) : 0;
        }
        size = other.size;
        if (size) memcpy(data, other.data, size * 4);
    }
    return *this;
}
