// Candidate for 0x00A377A0 CResGFF::WriteFieldBYTE.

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
    int WriteFieldBYTE(void* structRef, unsigned char value, char* label);
};

// FUNCTION: 0x00A377A0
int CResGFF::WriteFieldBYTE(void* structRef, unsigned char value, char* label)
{
    if (structRef != 0 && label != 0) {
        if (unk60 != 0) {
            GrowBuffers();
        }
        void* f = 0;
        if (unkB0 != 0) {
            unsigned int index = FindFieldIndex(structRef, label);
            f = GetStructField(structRef, index);
        }
        if (f == 0) {
            f = AddField(structRef, label, 0);
            if (f == 0) {
                return 0;
            }
        }
        *(unsigned int*)((char*)f + 8) = value;
        return 1;
    }
    return 0;
}
