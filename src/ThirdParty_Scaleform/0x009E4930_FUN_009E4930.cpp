namespace GMemory {
void* __stdcall Alloc(unsigned int size);
void __stdcall Free(void* ptr);
}
class BufferThing {
public:
    unsigned int unk0;
    unsigned int capacity;
    void* data;
    void Resize(unsigned int size, unsigned int extra);
};
// FUNCTION: 0x009E4930
void BufferThing::Resize(unsigned int size, unsigned int extra) {
    unk0 = 0;
    if (size > capacity) {
        if (data != 0)
            GMemory::Free(data);
        unsigned int total = extra + size;
        capacity = total;
        void* newData;
        if (total != 0)
            newData = GMemory::Alloc(total);
        else
            newData = 0;
        data = newData;
    }
}
