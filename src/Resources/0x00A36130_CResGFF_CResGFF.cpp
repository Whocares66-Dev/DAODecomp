// Candidate for 0x00A36130 CResGFF::~CResGFF.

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
};

// FUNCTION: 0x00A36130
CResGFF::~CResGFF()
{
    if (unk1C != 0 && unk60 == 0) {
        operator delete(unk4C);
        operator delete(unk40);
        operator delete(unk38);
        operator delete(unk30);
        operator delete(unk28);
        operator delete(unk20);
        operator delete(unk1C);
    }
    unk4C = 0;
    unk40 = 0;
    unk38 = 0;
    unk30 = 0;
    unk28 = 0;
    unk20 = 0;
    unk1C = 0;
    ((Resources*)((char*)this + 0xac))->Release();
}
