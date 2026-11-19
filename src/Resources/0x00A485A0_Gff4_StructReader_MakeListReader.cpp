namespace Gff4 {
struct ListReader {
    void* data;
    unsigned int offset;
};
struct StructReader {
    char pad0[0xc];
    void* dataPtr;
    unsigned int* GetQword_0x0(unsigned int* out);
    void* MakeListReader(void* valueRef, void* result);
};
}

// FUNCTION: 0x00A485A0
void* Gff4::StructReader::MakeListReader(void* valueRef, void* result)
{
    unsigned int local_8[2];
    if (result != 0) {
        unsigned int idx = *(unsigned int*)((char*)*(void**)((char*)result + 8) + (unsigned int)dataPtr);
        if (idx != 0xffffffff) {
            char* base = *(char**)GetQword_0x0(local_8);
            unsigned int off = *(unsigned int*)(base + 0x18);
            char* data = base + off;
            ListReader* vr = (ListReader*)valueRef;
            vr->offset = idx;
            vr->data = data;
            return valueRef;
        }
    }
    unsigned int* vr = (unsigned int*)valueRef;
    vr[0] = 0;
    vr[1] = 0xffffffff;
    return valueRef;
}
