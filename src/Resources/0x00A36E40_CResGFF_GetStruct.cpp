// Candidate for 0x00A36E40 CResGFF::GetStruct.

class CResGFF {
public:
    char pad0[0x60];
    int unk60;
    char pad1[0xac - 0x64];

    unsigned int FindFieldIndex(unsigned int* structHandle, char* label);
    void* GetStructField(unsigned int* structHandle, unsigned int index);
    int GetStruct(int* outStruct, unsigned int* structHandle, char* label);
};

// FUNCTION: 0x00A36E40
int CResGFF::GetStruct(int* outStruct, unsigned int* structHandle, char* label)
{
    if (outStruct != 0 && structHandle != 0 && label != 0) {
        unsigned int index = FindFieldIndex(structHandle, label);
        int* field = (int*)GetStructField(structHandle, index);
        if (field != 0 && *field == 0xe) {
            *outStruct = field[2];
            return 1;
        }
    }
    return 0;
}
