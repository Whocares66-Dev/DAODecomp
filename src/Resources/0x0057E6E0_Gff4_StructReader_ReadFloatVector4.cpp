namespace Gff4 {
struct StructReader {
    char pad0[0xC];
    void* dataPtr;
    void* ReadFloatVector4(void* out, void* field, void* defaultValue);
};
}

namespace Stub {
unsigned int* __stdcall GetQword_0x0(unsigned int* out);
}

namespace Gff4 {
void* __cdecl CopyFloatVector4At(void* out, void* data, int offset);
}

// FUNCTION: 0x0057E6E0
void* Gff4::StructReader::ReadFloatVector4(void* out, void* field, void* defaultValue)
{
    if (field != 0) {
        unsigned int buf[2];
        unsigned int* p = Stub::GetQword_0x0(buf);
        char* base = (char*)*p;
        char* data = base + *(int*)(base + 0x18);
        int offset = *(int*)((char*)field + 8) + (int)dataPtr - (int)data;
        CopyFloatVector4At(out, data, offset);
        return out;
    }
    float* o = (float*)out;
    float* d = (float*)defaultValue;
    o[0] = d[0];
    o[1] = d[1];
    o[2] = d[2];
    o[3] = d[3];
    return out;
}
