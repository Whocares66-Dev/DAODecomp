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
    int pad7[(0xb0 - 0xac) / 4];
    int unkB0;

    void* GetStructField(void* structRef, unsigned int index);
};

// FUNCTION: 0x00A369A0
void* CResGFF::GetStructField(void* structRef, unsigned int index)
{
    unsigned int* e = (unsigned int*)structRef;
    int* base;
    if (e != 0 && (base = unk28) != 0) {
        unsigned int count = e[2];
        if (index < count) {
            if (count != 1) {
                unsigned int off = e[1] + index * 4;
                int* tbl = unk40;
                if (tbl != 0 && off + 4 <= (unsigned int)unk1C[0xb]) {
                    unsigned int idx = *(unsigned int*)((char*)tbl + off);
                    if (unk1C != 0 && idx < (unsigned int)unk1C[5]) {
                        return (char*)base + idx * 12;
                    }
                }
            } else {
                unsigned int first = e[1];
                if (first < (unsigned int)unk1C[5]) {
                    return (char*)base + first * 12;
                }
            }
        }
    }
    return 0;
}
