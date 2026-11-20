#include <string.h>

struct FieldRec {
    int a, b, c;
};

class CResGFF {
public:
    virtual ~CResGFF();
    void* GetStructEntry(unsigned int* structHandle);
    void* AddLabel(char* label);
    void* AllocFieldIndices(int oldOffset, unsigned int oldSize, int newSize);
    int pad0[1];
    int unk8;
    int pad1[4];
    int* unk1C;
    int* unk20;
    int pad1b[1];
    char* unk28;
    int unk2C;
    int pad2[4];
    int unk40;

    void* AddField(unsigned int* structHandle, char* label, unsigned int type);
};

// FUNCTION: 0x00A36B90
void* CResGFF::AddField(unsigned int* structHandle, char* label, unsigned int type)
{
    if (label == 0) {
        return 0;
    }
    int* entry = (int*)GetStructEntry(structHandle);
    if (entry == 0) {
        return 0;
    }
    int count = unk1C[5];
    if ((unsigned int)count >= (unsigned int)unk2C) {
        unk2C = unk8 + count;
        unk8 *= 2;
        FieldRec* dst = new FieldRec[unk2C];
        memcpy(dst, unk28, count * 12);
        operator delete(unk28);
        unk28 = (char*)dst;
    }
    unk1C[5] = count + 1;
    int ebx = entry[2];
    if (ebx == 0) {
        entry[1] = (int)count;
    } else {
        void* p;
        if (ebx == 1) {
            p = AllocFieldIndices(-1, 0, 8);
            if (p == 0) {
                return 0;
            }
            *(int*)p = entry[1];
        } else {
            int oldOff = entry[1];
            unsigned int oldSize = ebx * 4;
            p = AllocFieldIndices(oldOff, oldSize, oldSize + 4);
            if (p == 0) {
                return 0;
            }
        }
        ((int*)p)[ebx] = (int)count;
        entry[1] = (int)p - unk40;
    }
    entry[2] = ebx + 1;
    void* lbl = AddLabel(label);
    unsigned int off = count * 12;
    *(void**)(unk28 + off + 4) = lbl;
    *(unsigned int*)(unk28 + off) = type;
    *(int*)(unk28 + off + 8) = -1;
    return unk28 + off;
}
