// Candidate for 0x00A37810 CResGFF::WriteFieldWORD.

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
    unsigned int AddStruct(unsigned int type);
    void* AddField(void* structRef, char* label, unsigned int type);
    unsigned int FindFieldIndex(void* structRef, char* label);
    void* GetStructField(void* structRef, unsigned int index);
    int WriteFieldWORD(void* structRef, unsigned short value, char* label);
};

// FUNCTION: 0x00A37810
int CResGFF::WriteFieldWORD(void* structRef, unsigned short value, char* label)
{
    void* p;
    if (structRef != 0 && label != 0) {
        if (unk60 != 0) {
            GrowBuffers();
        }
        if (unkB0 != 0) {
            unsigned int index = FindFieldIndex(structRef, label);
            p = GetStructField(structRef, index);
            if (p != 0) {
                goto store;
            }
        }
        p = AddField(structRef, label, 2);
        if (p != 0) {
store:
            ((int*)p)[2] = value;
            return 1;
        }
    }
    return 0;
}
