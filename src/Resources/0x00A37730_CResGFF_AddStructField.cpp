// Candidate for 0x00A37730 CResGFF::AddStructField.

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

    void GrowBuffers();
    unsigned int AddStruct(unsigned int type);
    void* AddField(unsigned int* structHandle, char* label, unsigned int type);
    int AddStructField(int* outStructIndex, void* structRef, char* label, unsigned int structType);
};

// FUNCTION: 0x00A37730
int CResGFF::AddStructField(int* outStructIndex, void* structRef, char* label, unsigned int structType)
{
    if (outStructIndex != 0 && structRef != 0 && label != 0) {
        if (unk60 != 0) {
            GrowBuffers();
        }
        void* field = AddField((unsigned int*)structRef, label, 0xe);
        if (field != 0) {
            unsigned int s = AddStruct(structType);
            if (s != 0xffffffff) {
                ((unsigned int*)field)[2] = s;
                *outStructIndex = (int)s;
                return 1;
            }
        }
    }
    return 0;
}
