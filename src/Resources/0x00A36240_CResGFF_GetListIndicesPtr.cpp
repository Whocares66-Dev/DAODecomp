// Candidate for 0x00A36240 CResGFF::GetListIndicesPtr.

class CResGFF {
public:
    void* GetStructField(void* structHandle, unsigned int index);
    unsigned int FindFieldIndex(void* structHandle, char* label);
    int GetFieldType(void* structRef, unsigned int label, int index);
    void* GetListIndicesPtr(void* fieldEntry, int* bytesLeft);

    int pad0[7];
    int* unk1C;
    int pad1[11];
    char* unk4C;
};

// FUNCTION: 0x00A36240
void* CResGFF::GetListIndicesPtr(void* fieldEntry, int* bytesLeft)
{
    if (fieldEntry != 0 && unk4C != 0) {
        unsigned int* e = (unsigned int*)fieldEntry;
        unsigned int limit = ((unsigned int*)unk1C)[13];
        if (e[2] < limit) {
            *bytesLeft = limit - e[2];
            unsigned int off = e[2];
            return (void*)(unk4C + off);
        }
    }
    return 0;
}
