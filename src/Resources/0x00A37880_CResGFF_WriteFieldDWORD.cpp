// Candidate for 0x00A37880 CResGFF::WriteFieldDWORD.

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
    int unkAC;
    int unkB0;

    void GrowBuffers();
    unsigned int FindFieldIndex(void* structHandle, const char* label);
    void* GetStructField(void* structHandle, unsigned int index);
    void* AddField(void* structHandle, const char* label, unsigned int type);
    int WriteFieldDWORD(void* structRef, unsigned int value, const char* label);
};

// FUNCTION: 0x00A37880
int CResGFF::WriteFieldDWORD(void* structRef, unsigned int value, const char* label)
{
    if (structRef != 0 && label != 0) {
        if (unk60 != 0) {
            GrowBuffers();
        }
        void* p = 0;
        if (unkB0 != 0) {
            unsigned int index = FindFieldIndex(structRef, label);
            p = GetStructField(structRef, index);
        }
        if (p == 0) {
            p = AddField(structRef, label, 4);
        }
        if (p != 0) {
            *(unsigned int*)((char*)p + 8) = value;
            return 1;
        }
    }
    return 0;
}
