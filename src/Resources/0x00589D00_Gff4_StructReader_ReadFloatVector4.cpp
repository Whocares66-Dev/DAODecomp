namespace Gff4 {
struct StructReader {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void* dataPtr;
    void* ReadFloatVector4(void* out, void* field, void* defaultValue);
};
void* __cdecl ReadFloatVector4At(void* out, void* data, int offset);
}

struct Stub {
    unsigned int* GetQword_0x0(unsigned int* out);
};

// FUNCTION: 0x00589D00
void* Gff4::StructReader::ReadFloatVector4(void* out, void* field, void* defaultValue)
{
    if (field != 0) {
        unsigned int buf[2];
        unsigned int* p = ((Stub*)this)->GetQword_0x0(buf);
        char* base = *(char**)p;
        void* data = base + *(int*)(base + 0x18);
        int offset = *(int*)((char*)field + 8) + (int)dataPtr - (int)data;
        ReadFloatVector4At(out, data, offset);
        return out;
    }
    ((float*)out)[0] = ((float*)defaultValue)[0];
    ((float*)out)[1] = ((float*)defaultValue)[1];
    ((float*)out)[2] = ((float*)defaultValue)[2];
    ((float*)out)[3] = ((float*)defaultValue)[3];
    return out;
}
