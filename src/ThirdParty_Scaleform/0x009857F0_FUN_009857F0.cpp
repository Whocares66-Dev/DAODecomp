#include <string.h>
struct Buffer {
    int pad[6];
    void* data;
    unsigned int capacity;
    unsigned int length;
    void Append(const void* source, unsigned int count);
};
namespace GMemory { void* __stdcall Realloc(void* ptr, unsigned int newSize); }

// Appends UTF-16 data, growing the buffer when required.
// FUNCTION: 0x009857F0
void Buffer::Append(const void* source, unsigned int count) {
    unsigned int needed = length + count;
    if (needed <= capacity) {
    } else {
        capacity = capacity + count;
        data = GMemory::Realloc(data, capacity * 2);
    }
    memcpy((char*)data + length * 2, source, count * 2);
    length += count;
}
