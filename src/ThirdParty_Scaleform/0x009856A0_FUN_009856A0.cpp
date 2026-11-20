#include <stddef.h>
struct Buffer {
    int pad0[6]; char* data; unsigned int capacity; unsigned int used;
    void Append(const void* src, unsigned int count);
};
namespace GMemory { void* __stdcall Realloc(void* ptr, unsigned int newSize); }
void* __cdecl memcpy(void* dst, const void* src, size_t count);
// Appends bytes to a buffer, growing its allocation when needed.`r`n// FUNCTION: 0x009856A0
void Buffer::Append(const void* src, unsigned int count) {
    if (used + count > capacity) {
        unsigned int newSize = capacity + count;
        capacity = newSize;
        data = (char*)GMemory::Realloc(data, newSize);
    }
    memcpy(data + used, src, count);
    used += count;
}
