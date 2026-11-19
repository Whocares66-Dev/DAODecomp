// Candidate for 0x00A361D0 CResGFF::GetStructEntry.

class CResGFF {
public:
    void* GetStructEntry(unsigned int* structHandle);
    int pad0[7];
    int* unk1C;
    int* unk20;
};

// FUNCTION: 0x00A361D0
void* CResGFF::GetStructEntry(unsigned int* structHandle)
{
    if (structHandle != 0) {
        int* a = unk1C;
        if (a != 0) {
            int* b = unk20;
            if (b != 0) {
                if (*structHandle < (unsigned int)a[3]) {
                    return (void*)((char*)b + *structHandle * 12);
                }
            }
        }
    }
    return 0;
}
