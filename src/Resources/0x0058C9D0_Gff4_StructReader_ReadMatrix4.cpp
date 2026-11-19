#include <xmmintrin.h>

namespace Gff4 {
void* __cdecl ReadMatrix4At(void* out, unsigned char* base, int offset);

struct Stub {
    int* GetQword_0x0(unsigned int* out);
};

struct StructReader {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void* dataPtr;
    void* ReadMatrix4(void* out, void* field, void* defaultValue);
};
}

// FUNCTION: 0x0058C9D0
void* Gff4::StructReader::ReadMatrix4(void* out, void* field, void* defaultValue)
{
    if (field != 0) {
        unsigned int local[2];
        int* r = ((Stub*)this)->GetQword_0x0(local);
        unsigned char* base = (unsigned char*)(*r + *(int*)(*r + 0x18));
        int offset = *(int*)((char*)field + 8) + (int)dataPtr - (int)base;
        ReadMatrix4At(out, base, offset);
        return out;
    }
    __m128* d = (__m128*)defaultValue;
    __m128* o = (__m128*)out;
    o[0] = d[0];
    o[1] = d[1];
    o[2] = d[2];
    o[3] = d[3];
    return out;
}
