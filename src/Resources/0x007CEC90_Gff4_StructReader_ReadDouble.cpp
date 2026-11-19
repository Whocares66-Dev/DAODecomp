// Candidate for 0x007CEC90 Gff4::StructReader::ReadDouble.

double __cdecl GetDoubleAtOffset(char *base, int offset);

namespace Gff4 {
struct StructReader {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void* dataPtr;
    unsigned int* GetQword_0x0(unsigned int* out);
    double ReadDouble(void* field, double* default_);
};
}

// FUNCTION: 0x007CEC90
double Gff4::StructReader::ReadDouble(void* field, double* default_)
{
    if (field != 0) {
        unsigned int local[2];
        unsigned int* q = GetQword_0x0(local);
        char* obj = *(char**)q;
        int rel = *(int*)(obj + 0x18);
        char* base = obj + rel;
        return GetDoubleAtOffset(base, ((int*)field)[2] + (int)dataPtr - (int)base);
    }
    return *default_;
}
