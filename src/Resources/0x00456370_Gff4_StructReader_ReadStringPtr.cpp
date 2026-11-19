namespace Gff4 {
struct StructReader {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void* dataPtr;
    void* ReadStringPtr(void* field, void* defaultValue);
};
__declspec(noinline) void* ReadStringPtrAt(void* base, int offset) { return base; }
}

struct Stub {
    unsigned int* GetQword_0x0(unsigned int* out);
};

// FUNCTION: 0x00456370
void* Gff4::StructReader::ReadStringPtr(void* field, void* defaultValue)
{
    if (field != 0) {
        unsigned int buf[2];
        int* p = *(int**)((Stub*)this)->GetQword_0x0(buf);
        int* base = (int*)(p[6] + (int)p);
        int offset = (int)dataPtr + ((int*)field)[2] - (int)base;
        return Gff4::ReadStringPtrAt(base, offset);
    }
    return *(void**)defaultValue;
}
