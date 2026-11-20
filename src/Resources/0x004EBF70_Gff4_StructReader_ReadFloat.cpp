namespace Gff4 {
__declspec(noinline) float ReadFloat(void* base, int fieldOffset) { return *(float*)((char*)base + fieldOffset); }

struct StructReader {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void* dataPtr;
    void* GetQword_0x0(unsigned int* out);
    float ReadFloat(void* field, float* defaultValue);
};
}

// FUNCTION: 0x004EBF70
float Gff4::StructReader::ReadFloat(void* field, float* defaultValue)
{
    if (field != 0) {
        unsigned int local[2];
        int obj = *(int*)GetQword_0x0(local);
        int base = *(int*)(obj + 0x18) + obj;
        int off = (int)dataPtr + *(int*)((char*)field + 8) - base;
        return Gff4::ReadFloat((void*)base, off);
    }
    return *defaultValue;
}

