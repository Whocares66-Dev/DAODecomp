namespace Stub {
struct Qword {
    unsigned int* GetQword_0x0(unsigned int* out);
};
}

namespace Gff4 {
unsigned char ReadByte(void* base, int fieldOffset);

struct StructReader {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void* dataPtr;
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

// FUNCTION: 0x004EBFC0
unsigned char Gff4::StructReader::ReadByte(void* field, unsigned char* defaultValue)
{
    if (field != 0) {
        unsigned int buf[2];
        Stub::Qword* s = reinterpret_cast<Stub::Qword*>(this);
        unsigned int* q = s->GetQword_0x0(buf);
        int b = *(int*)(*(int*)q + 0x18) + *(int*)q;
        return Gff4::ReadByte((void*)b, ((int*)field)[2] + (int)dataPtr - b);
    }
    return *defaultValue;
}
