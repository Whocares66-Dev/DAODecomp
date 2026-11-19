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

    unsigned int FindFieldIndex(unsigned int* structHandle, char* label);
    void* GetStructField(unsigned int* structHandle, unsigned int index);
    void* GetListIndicesPtr(void* fieldEntry, int* bytesLeft);
    int GetList(void* outList, unsigned int* structHandle, char* label);
};

// FUNCTION: 0x00A36CF0
int CResGFF::GetList(void* outList, unsigned int* structHandle, char* label)
{
    if (outList != 0 && structHandle != 0 && label != 0) {
        unsigned int index = FindFieldIndex(structHandle, label);
        int* fieldEntry = (int*)GetStructField(structHandle, index);
        if (fieldEntry != 0 && *fieldEntry == 0xf) {
            int bytesLeft;
            void* p = GetListIndicesPtr(fieldEntry, &bytesLeft);
            if (p != 0 && (unsigned int)bytesLeft >= 4) {
                *(unsigned int*)outList = *structHandle;
                strncpy((char*)outList + 4, label, 0x10);
                return 1;
            }
        }
    }
    return 0;
}
