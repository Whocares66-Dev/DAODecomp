#include <string.h>

void __cdecl operator_delete(void* p);
void* __cdecl operator_new(unsigned int size);

struct Label { int a[4]; };
class CResGFF {
public:
    virtual ~CResGFF();
    int pad0[2];
    int unk0C;
    int pad1[3];
    int* unk1C;
    int pad2[4];
    int* unk30;
    int unk34;

    int AddLabel(char* label);
};

// FUNCTION: 0x00A365D0
int CResGFF::AddLabel(char* label)
{
    if (unk1C != 0 && unk30 != 0) {
        unsigned int uVar1 = (unsigned int)unk1C[7];
        char key[16];
        memset(key, 0, 16);
        strncpy(key, label, 0x10);
        int* k = (int*)key;
        unsigned int uVar5 = uVar1;
        if (uVar1 > 0) {
            int* p = (int*)((char*)unk30 + uVar1 * 0x10 - 8);
            do {
                if (k[0] == p[-2] && k[1] == p[-1] &&
                    k[2] == p[0] && k[3] == p[1]) {
                    return (int)uVar5 - 1;
                }
                uVar5 = uVar5 - 1;
                p = p - 4;
            } while (uVar5 > 0);
        }
        if (uVar1 >= (unsigned int)unk34) {
            int iVar2 = unk0C;
            unk34 = iVar2 + (int)uVar1;
            unk0C = iVar2 * 2;
            
            void* dst = new Label[*(volatile int*)&unk34];
            memcpy(dst, unk30, uVar1 << 4);
            operator_delete(unk30);
            unk30 = (int*)dst;
        }
        unk1C[7] = (int)(uVar1 + 1);
        int* e = (int*)((char*)unk30 + uVar1 * 0x10);
        e[0] = k[0];
        e[1] = k[1];
        e[2] = k[2];
        e[3] = k[3];
        return (int)uVar1;
    }
    return -1;
}


