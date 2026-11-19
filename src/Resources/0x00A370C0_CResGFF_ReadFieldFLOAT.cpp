// Candidate for 0x00A370C0 CResGFF::ReadFieldFLOAT.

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

    float ReadFieldFLOAT(unsigned int* structHandle, char* label, int* success, float defaultValue);
    unsigned int FindFieldIndex(unsigned int* structHandle, char* label);
    void* GetStructField(unsigned int* structHandle, unsigned int index);
};

// FUNCTION: 0x00A370C0
float CResGFF::ReadFieldFLOAT(unsigned int* structHandle, char* label, int* success, float defaultValue)
{
    if (structHandle == 0 || label == 0) {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int* field = (int*)GetStructField(structHandle, index);
    if (field != 0 && *field == 8) {
        *success = 1;
        int bits = field[2];
        return *(float*)&bits;
    }
    *success = 0;
    return defaultValue;
}
