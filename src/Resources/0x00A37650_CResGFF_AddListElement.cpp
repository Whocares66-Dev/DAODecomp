class CResGFF {
public:
    virtual ~CResGFF();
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
    unsigned int AddStruct(unsigned int type);
    unsigned int FindFieldIndex(void* structRef, char* label);
    void* GetStructField(void* structRef, unsigned int index);
    void* GetListIndicesPtr(void* fieldEntry, int* bytesLeft);
    void* AllocListIndices(int oldOffset, unsigned int oldSize, int newSize);
    int AddListElement(int* outStructIndex, void* listRef, unsigned int structType);
};

// FUNCTION: 0x00A37650
int CResGFF::AddListElement(int* outStructIndex, void* listRef, unsigned int structType)
{
    unsigned int pvVar1 = (unsigned int)listRef;
    if (pvVar1 == 0 || outStructIndex == 0) {
        return 0;
    }
    if (unk60 != 0) {
        GrowBuffers();
    }
    int* fieldEntry = (int*)GetStructField((void*)pvVar1, FindFieldIndex((void*)pvVar1, (char*)pvVar1 + 4));
    if (fieldEntry == 0 || *fieldEntry != 0xf) {
        return 0;
    }
    int* piVar4 = (int*)GetListIndicesPtr(fieldEntry, (int*)&listRef);
    if (piVar4 == 0 || (unsigned int)listRef < 4) {
        return 0;
    }
    int n = *piVar4;
    unsigned int need = (unsigned int)(n * 4 + 4);
    if ((unsigned int)listRef < need) {
        return 0;
    }
    int oldOff = fieldEntry[2];
    int* newList = (int*)AllocListIndices(oldOff, need, n * 4 + 8);
    if (newList == 0) {
        return 0;
    }
    fieldEntry[2] = (int)newList - (int)unk4C;
    unsigned int r = AddStruct(structType);
    *outStructIndex = (int)r;
    if (r == 0xffffffff) {
        return 0;
    }
    *newList = n + 1;
    newList[n + 1] = *outStructIndex;
    return 1;
}
