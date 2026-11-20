struct Buffer {
    int pad0[6];
    void* data;
    unsigned int capacity;
    unsigned int used;
    void Write(unsigned int value);
};
namespace GMemory { void* __stdcall Realloc(void* ptr, unsigned int newSize); }
void __stdcall FUN_0090EA90(void* dest, unsigned int* written, unsigned int value);
// FUNCTION: 0x009856F0
void Buffer::Write(unsigned int value)
{
    if (used + 6 > capacity) {
        unsigned int newSize = capacity + 6;
        capacity = newSize;
        data = GMemory::Realloc(data, newSize);
    }
    unsigned int written = 0;
    FUN_0090EA90((char*)data + used, &written, value);
    used += written;
}

