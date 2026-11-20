namespace GMemory {
void __stdcall Free(void* ptr);
void* __stdcall Alloc(unsigned int size);
}

struct ScaleformBuffer12 {
    unsigned int length;
    unsigned int capacity;
    void* data;
    void FUN_009E1BE0(unsigned int requested, unsigned int extra);
};

// Resets length, reallocating storage of requested + extra 8-byte units when requested exceeds capacity.
// FUNCTION: 0x009E1BE0
void ScaleformBuffer12::FUN_009E1BE0(unsigned int requested, unsigned int extra) {
    length = 0;
    if (requested > capacity) {
        if (data)
            GMemory::Free(data);
        capacity = extra + requested;
        data = capacity ? GMemory::Alloc(capacity * 8) : 0;
    }
    length = requested;
}
