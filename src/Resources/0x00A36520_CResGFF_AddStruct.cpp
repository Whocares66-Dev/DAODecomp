#include <string.h>

void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);
void* __cdecl memcpy(void* dst, const void* src, size_t count);

struct CResGFFEntry {
    unsigned int type;
    int a;
    int b;
};

class CResGFF {
public:
    virtual ~CResGFF();
    int unk4;
    int pad0[5];
    int* unk1C;
    int* unk20;
    int unk24;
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

    unsigned int AddStruct(unsigned int type);
};

// FUNCTION: 0x00A36520
unsigned int CResGFF::AddStruct(unsigned int type)
{
    if (unk1C != 0 && unk20 != 0) {
        unsigned int count = (unsigned int)unk1C[3];
        if (count >= (unsigned int)unk24) {
            unsigned int old = (unsigned int)unk4;
            unk24 = (int)(old + count);
            unk4 = (int)(old * 2);
            CResGFFEntry* dst = new CResGFFEntry[*(volatile int*)&unk24];
            memcpy(dst, unk20, count * 12);
            operator_delete(unk20);
            unk20 = (int*)dst;
        }
        unk1C[3] = count + 1;
        unsigned int off = count * 12;
        *(unsigned int*)((char*)unk20 + off) = type;
        *(int*)((char*)unk20 + off + 4) = -1;
        *(int*)((char*)unk20 + off + 8) = 0;
        return count;
    }
    return 0xffffffff;
}
