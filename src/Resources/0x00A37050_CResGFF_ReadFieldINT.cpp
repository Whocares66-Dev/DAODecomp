// Candidate for 0x00A37050 CResGFF::ReadFieldINT. Check: python tools/daocheck.py <this file>

class CResGFF {
public:
    char pad0[0x60];
    int unk60;
    int ReadFieldINT(unsigned int* structHandle, char* label, int* success, int defaultValue);
    void* GetStructField(unsigned int* structHandle, unsigned int index);
    unsigned int FindFieldIndex(unsigned int* structHandle, char* label);
};

// FUNCTION: 0x00A37050
int CResGFF::ReadFieldINT(unsigned int* structHandle, char* label, int* success, int defaultValue)
{
    if (structHandle == 0 || label == 0) {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int* field = (int*)GetStructField(structHandle, index);
    if (field != 0 && *field == 5) {
        *success = 1;
        return field[2];
    }
    *success = 0;
    return defaultValue;
}
