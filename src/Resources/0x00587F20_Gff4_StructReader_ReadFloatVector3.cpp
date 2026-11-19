namespace Gff4 {
struct StructReader {
    char pad0[0xC];
    void* dataPtr;
    void* ReadFloatVector3(void* outVector3, const void* valueRef, const float* defaultValue);
};
void CopyFloatVector3(float* dst, const void* base, int offset);
}

struct Stub {
    void* GetQword_0x0(unsigned int* out);
};

// FUNCTION: 0x00587F20
void* Gff4::StructReader::ReadFloatVector3(void* outVector3, const void* valueRef, const float* defaultValue)
{
    if (valueRef != 0) {
        unsigned int local[2];
        int* p = (int*)((Stub*)this)->GetQword_0x0(local);
        int q = *p;
        int base = q + *(int*)(q + 0x18);
        int* ref = (int*)valueRef;
        int offset = (int)dataPtr + ref[2] - base;
        CopyFloatVector3((float*)outVector3, (const void*)base, offset);
        return outVector3;
    }
    ((float*)outVector3)[0] = defaultValue[0];
    ((float*)outVector3)[1] = defaultValue[1];
    ((float*)outVector3)[2] = defaultValue[2];
    return outVector3;
}
