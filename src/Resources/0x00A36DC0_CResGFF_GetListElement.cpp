// Candidate for 0x00A36DC0 CResGFF::GetListElement.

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

    unsigned int FindFieldIndex(unsigned int* structHandle, char* label);
    void* GetStructField(unsigned int* structHandle, unsigned int index);
    void* GetListIndicesPtr(void* fieldEntry, int* bytesLeft);
    int GetListElement(unsigned int* outStruct, unsigned int* list, unsigned int index);
};

// FUNCTION: 0x00A36DC0
int CResGFF::GetListElement(unsigned int* outStruct, unsigned int* list, unsigned int index)
{
    int bytesLeft;
    unsigned int* puVar2;
    int* fieldEntry;
    if (outStruct != 0 && list != 0) {
        unsigned int fieldIndex = FindFieldIndex(list, (char*)list + 4);
        fieldEntry = (int*)GetStructField(list, fieldIndex);
        if (fieldEntry != 0 && *fieldEntry == 0xf) {
            puVar2 = (unsigned int*)GetListIndicesPtr(fieldEntry, &bytesLeft);
            if (puVar2 != 0 && (unsigned int)bytesLeft >= index * 4 + 8) {
                unsigned int element = puVar2[index + 1];
                if (index < puVar2[0] && element < (unsigned int)unk1C[3]) {
                    outStruct[0] = element;
                    return 1;
                }
            }
        }
    }
    return 0;
}



