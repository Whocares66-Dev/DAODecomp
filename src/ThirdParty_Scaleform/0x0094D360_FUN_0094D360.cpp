// Rounds a buffer capacity to 4 KiB and reallocates when shrinking by more than 4 KiB.
namespace GMemory { void* __stdcall Realloc(void* ptr, unsigned int newSize); }

struct GMemoryBuffer {
    void* data;
    unsigned int capacity;
    void* Resize(unsigned int requested);
};

// FUNCTION: 0x0094D360
void* GMemoryBuffer::Resize(unsigned int requested) {
    unsigned int newSize = (requested + 0xfffU) & 0xfffff000U;
    if (capacity < newSize)
        goto reallocate;
    if (capacity <= newSize)
        goto done;
    if (capacity - newSize <= 0x1000U)
        goto done;
reallocate:
    data = GMemory::Realloc(data, newSize);
    capacity = newSize;
done:
    return data;
}
