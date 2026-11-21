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

    void* GetStructField(unsigned int* structHandle, unsigned int index);
};

// FUNCTION: 0x00A36A10
void* CResGFF::GetStructField(unsigned int* structHandle, unsigned int index)
{
    int* entry = (int*)GetStructEntry(structHandle);
    int* base;
    unsigned int count;
    unsigned int first;
    if (entry == 0) goto invalid;
    base = unk28;
    if (base == 0) goto invalid;
    count = entry[2];
    if (index >= count) goto invalid;
    if (count == 1) {
        first = entry[1];
        if (first >= (unsigned int)unk1C[5]) goto invalid;
        return (char*)base + first * 12;
invalid:
        return 0;
    }
    if (unk40 != 0) {
        int* p = unk1C;
        if ((unsigned int)(entry[1] + 4 + index * 4) <= (unsigned int)p[0xb]) {
            unsigned int v = *(unsigned int*)((char*)unk40 + index * 4 + entry[1]);
            if (unk1C != 0 && v < (unsigned int)unk1C[5]) {
                return (char*)base + v * 12;
            }
        }
    }
    return 0;
}
