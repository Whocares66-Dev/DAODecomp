// Candidate for 0x00A36200 CResGFF::GetFieldDataPtr.

class CResGFF {
public:
    void* GetStructField(void* structHandle, unsigned int index);
    unsigned int FindFieldIndex(void* structHandle, char* label);
    int GetFieldType(void* structRef, unsigned int label, int index);
    void* GetFieldDataPtr(void* fieldEntry, int* bytesLeft);
    int pad0[7];
    int* unk1C;
    int pad1[6];
    int unk38;
};

// FUNCTION: 0x00A36200
void* CResGFF::GetFieldDataPtr(void* fieldEntry, int* bytesLeft)
{
    if (fieldEntry != 0 && unk38 != 0) {
        unsigned int* e = (unsigned int*)fieldEntry;
        unsigned int limit = ((unsigned int*)unk1C)[9];
        if (e[2] < limit) {
            *bytesLeft = limit - e[2];
            return (void*)(e[2] + unk38);
        }
    }
    return 0;
}
