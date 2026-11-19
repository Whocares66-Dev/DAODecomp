namespace Stub {
struct Qword {
    unsigned int* GetQword_0x0(unsigned int* out);
};
}

namespace Gff4 {
unsigned int ReadDwordAt(void* base, unsigned int offset);

struct StructReader {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void* dataPtr;
    unsigned int ReadDword(unsigned int* field, unsigned int* value);
};
}

// FUNCTION: 0x004E4300
unsigned int Gff4::StructReader::ReadDword(unsigned int* field, unsigned int* value)
{
    if (field != 0) {
        unsigned int buf[2];
        Stub::Qword* s = reinterpret_cast<Stub::Qword*>(this);
        unsigned int* q = s->GetQword_0x0(buf);
        int b = *(int*)(*(int*)q + 0x18) + *(int*)q;
        return Gff4::ReadDwordAt((void*)b, field[2] + (unsigned int)dataPtr - b);
    }
    return *value;
}
