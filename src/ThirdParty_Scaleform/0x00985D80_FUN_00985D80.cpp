struct Buffer {
    void* data;
    unsigned int length;
    unsigned int capacity;
    void FUN_00985D80(int unused, const void* source, unsigned int count);
};

namespace GMemory { void* __stdcall Realloc(void* ptr, unsigned int newSize); }
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);
unsigned int __cdecl FUN_00985090(const void* source);

// Copies or measures a Scaleform buffer before updating its length.
// FUNCTION: 0x00985D80
void Buffer::FUN_00985D80(int, const void* source, unsigned int count) {
    if (count == 0xffffffff) {
        count = FUN_00985090(source);
    }
    if (capacity < count) {
        void* oldData = data;
        unsigned int newSize = count * 2;
        data = GMemory::Realloc(oldData, newSize);
        capacity = count;
    }
    if (count > 0) {
        memcpy(data, source, count * 2);
    }
    length = count;
}

