// Candidate for 0x00A37960 CResGFF::WriteFieldFLOAT.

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
    int pad7[1];
    int unkB0;

    void GrowBuffers();
    unsigned int AddStruct(unsigned int type);
    void* AddField(unsigned int* structHandle, char* label, unsigned int type);
    unsigned int FindFieldIndex(unsigned int* structHandle, char* label);
    void* GetStructField(unsigned int* structHandle, unsigned int index);
    int WriteFieldFLOAT(void* structRef, float value, const char* label);
};

// FUNCTION: 0x00A37960
int CResGFF::WriteFieldFLOAT(void* structRef, float value, const char* label)
{
    if (structRef != 0 && label != 0) {
        void* p = 0;
        if (unk60 != 0) {
            GrowBuffers();
        }
        if (unkB0 != 0) {
            unsigned int index = FindFieldIndex((unsigned int*)structRef, (char*)label);
            p = GetStructField((unsigned int*)structRef, index);
        }
        if (p == 0) {
            p = AddField((unsigned int*)structRef, (char*)label, 8);
        }
        if (p != 0) {
            *(int*)((char*)p + 8) = *(int*)&value;
            return 1;
        }
    }
    return 0;
}
