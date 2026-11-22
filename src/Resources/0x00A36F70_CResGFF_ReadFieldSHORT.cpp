// Candidate for 0x00A36F70 CResGFF::ReadFieldSHORT.

#include "Resources.h"  // verified class header (tools/adopt.py)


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

    short ReadFieldSHORT(void* structRef, char* label, int* success, short defaultValue);
    unsigned int FindFieldIndex(void* structHandle, char* label);
    void* GetStructField(void* structHandle, unsigned int index);
};

// FUNCTION: 0x00A36F70
short CResGFF::ReadFieldSHORT(void* structRef, char* label, int* success, short defaultValue)
{
    if (structRef == 0 || label == 0) {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structRef, label);
    int* piVar1 = (int*)GetStructField(structRef, index);
    if (piVar1 != 0 && *piVar1 == 3) {
        *success = 1;
        return (short)piVar1[2];
    }
    *success = 0;
    return defaultValue;
}
