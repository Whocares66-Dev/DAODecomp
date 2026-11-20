struct SourceBuffer {
    void* data;
    unsigned count;
};

struct DestinationBuffer {
    void* data;
    unsigned count;
    unsigned capacity;

    DestinationBuffer* Copy(const SourceBuffer* source, int unused);
};

void* __stdcall GMemory_Alloc(unsigned int size);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

// FUNCTION: 0x00984F60
DestinationBuffer* DestinationBuffer::Copy(const SourceBuffer* source, int unused) {
    void* dst = GMemory_Alloc(source->count * 2);
    data = dst;
    count = source->count;
    capacity = count;
    memcpy(dst, source->data, source->count * 2);
    return this;
}
