#include <string.h>

void* operator_new(unsigned int size);
void operator delete(void* p);

class CResGFF {
public:
    virtual ~CResGFF();
    int pad0[4];
    int unk14;
    int pad0b;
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
    int unk44;
    int unk48;
    int* unk4C;
    int pad5[4];
    int unk60;
    char pad6[0xac - 0x64];
    int pad7[(0xb0 - 0xac) / 4];
    int unkB0;

    void* AllocFieldIndices(int oldOffset, unsigned int oldSize, int newSize);
};

// FUNCTION: 0x00A367E0
void* CResGFF::AllocFieldIndices(int oldOffset, unsigned int oldSize, int newSize)
{
    int* piVar2 = unk1C;
    if (piVar2 != 0 && unk40 != 0) {
        int iVar4 = piVar2[0xb];
        if (iVar4 == (int)(oldSize + oldOffset)) {
            iVar4 = oldOffset;
        }
        int endOff = iVar4 + newSize;
        if ((unsigned int)endOff >= (unsigned int)unk44) {
            unk44 = unk14 + iVar4 + newSize;
            unk14 = unk14 + unk14;
            void* dst = operator_new(unk44);
            memcpy(dst, unk40, unk1C[0xb]);
            operator delete(unk40);
            unk40 = (int*)dst;
        }
        if (iVar4 != oldOffset) {
            char* base = (char*)unk40;
            memcpy(base + iVar4, base + oldOffset, oldSize);
            unk48 += oldSize;
        }
        unk1C[0xb] = endOff;
        return (char*)unk40 + iVar4;
    }
    return 0;
}
