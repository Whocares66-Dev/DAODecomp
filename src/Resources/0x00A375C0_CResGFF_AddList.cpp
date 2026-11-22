#include <string.h>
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

    void GrowBuffers();
    void* AllocListIndices(int oldOffset, unsigned int oldSize, int newSize);
    void* AddField(void* structRef, char* label, unsigned int type);
    int AddList(void* outListRef, void* structRef, char* label);
};

// FUNCTION: 0x00A375C0
int CResGFF::AddList(void* outListRef, void* structRef, char* label)
{
    if (outListRef != 0 && structRef != 0 && label != 0) {
        if (unk60 != 0) {
            GrowBuffers();
        }
        void* p = AddField(structRef, label, 0xf);
        unsigned int* puVar2 = 0;
        if (p != 0) {
            puVar2 = (unsigned int*)AllocListIndices(*(int*)((char*)p + 8), 0, 4);
        }
        if (puVar2 == 0) {
            return 0;
        }
        *(int*)((char*)p + 8) = (int)puVar2 - (int)unk4C;
        *puVar2 = 0;
        *(unsigned int*)outListRef = *(unsigned int*)structRef;
        strncpy((char*)outListRef + 4, label, 0x10);
        return 1;
    }
    return 0;
}
