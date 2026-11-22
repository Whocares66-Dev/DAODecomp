#include <string.h>

void* operator_new(unsigned int size);
void operator delete(void* p);

class CResGFF {
public:
    virtual ~CResGFF();
    int pad0[3];
    int unk10;
    int pad0b[2];
    int* unk1C;
    int* unk20;
    int pad1[1];
    int* unk28;
    int pad2[1];
    int* unk30;
    int pad3[1];
    int* unk38;
    int unk3C;
    int* unk40;
    int pad4[2];
    int* unk4C;
    int pad5[4];
    int unk60;
    char pad6[0xac - 0x64];

    void* AllocFieldData(int oldOffset, unsigned int oldSize, int newSize);
};

// FUNCTION: 0x00A36730
void* CResGFF::AllocFieldData(int oldOffset, unsigned int oldSize, int newSize)
{
    int* piVar1 = unk1C;
    if (piVar1 != 0 && unk38 != 0) {
        int iVar3 = piVar1[9];
        if (iVar3 == (int)(oldSize + oldOffset)) {
            iVar3 = oldOffset;
        }
        int endOff = iVar3 + newSize;
        if ((unsigned)endOff >= (unsigned)unk3C) {
            unk3C = unk10 + iVar3 + newSize;
            unk10 = unk10 + unk10;
            void* dst = operator_new(unk3C);
            memcpy(dst, unk38, unk1C[9]);
            operator delete(unk38);
            unk38 = (int*)dst;
        }
        if (iVar3 != oldOffset) {
            memcpy((char*)unk38 + iVar3, (char*)unk38 + oldOffset, oldSize);
        }
        unk1C[9] = endOff;
        return (char*)unk38 + iVar3;
    }
    return 0;
}
