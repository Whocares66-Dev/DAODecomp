// Candidate for 0x00A36A90 CResGFF::FindFieldIndex.
#include <string.h>

class CResGFF {
public:
    virtual ~CResGFF();
    void* GetStructEntry(unsigned int* structHandle);
    int pad0[6];
    int* unk1C;
    int* unk20;
    int pad1[1];
    int* unk28;
    int pad2[1];
    int* unk30;
    int pad3[1];
    int* unk38;
    int pad3b[1];
    int* unk40;
    int pad4[2];
    int* unk4C;
    int pad5[4];
    int unk60;
    char pad6[0xac - 0x64];
    int pad7[(0xb0 - 0xac) / 4];
    int unkB0;

    unsigned int GetStructFieldCount(void* structEntry);
    void* GetStructField(void* structEntry, unsigned int index);
    unsigned int FindFieldIndex(unsigned int* structHandle, char* label);
};

// FUNCTION: 0x00A36A90
unsigned int CResGFF::FindFieldIndex(unsigned int* structHandle, char* label)
{
    char name[16];
    if (label == 0 || unk30 == 0) {
        return 0xffffffff;
    }
    memset(name, 0, 16);
    strncpy(name, label, 0x10);
    void* structEntry = GetStructEntry(structHandle);
    unsigned int count = GetStructFieldCount(structEntry);
    unsigned int index;
    for (index = 0; index < count; index++) {
        void* field = GetStructField(structEntry, index);
        if (field == 0) {
            return 0xffffffff;
        }
        unsigned int fi = *(unsigned int*)((char*)field + 4);
        if (fi >= (unsigned int)unk1C[7]) {
            return 0xffffffff;
        }
        int* p = (int*)(fi * 0x10 + (char*)unk30);
        int* n = (int*)name;
        if (n[0] == p[0] && n[1] == p[1] && n[2] == p[2] && n[3] == p[3]) {
            return index;
        }
    }
    return 0xffffffff;
}
