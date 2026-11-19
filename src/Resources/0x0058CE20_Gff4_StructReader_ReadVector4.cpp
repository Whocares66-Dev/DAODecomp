namespace Stub {
unsigned int* __stdcall GetQword_0x0(unsigned int* out);
}

namespace Gff4 {
void* __cdecl ReadVector4At(void* out, unsigned char* base, int offset);

struct StructReader {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void* dataPtr;
    void* ReadVector4(void* out, void* field, void* defaultValue);
};
}

// FUNCTION: 0x0058CE20
void* Gff4::StructReader::ReadVector4(void* out, void* field, void* defaultValue)
{
    unsigned int local[2];
    if (field != 0) {
        unsigned int* r = Stub::GetQword_0x0(local);
        unsigned char* obj = (unsigned char*)*r;
        unsigned char* base = obj + *(int*)(obj + 0x18);
        ReadVector4At(out, base, (int)((int)dataPtr + *(int*)((int)field + 8) - (int)base));
        return out;
    }
    *(unsigned int*)out = *(unsigned int*)defaultValue;
    *((unsigned int*)out + 1) = *((unsigned int*)defaultValue + 1);
    *((unsigned int*)out + 2) = *((unsigned int*)defaultValue + 2);
    *((unsigned int*)out + 3) = *((unsigned int*)defaultValue + 3);
    return out;
}
