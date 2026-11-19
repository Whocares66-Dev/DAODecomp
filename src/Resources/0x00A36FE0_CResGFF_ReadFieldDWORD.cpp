// Candidate for 0x00A36FE0 CResGFF::ReadFieldDWORD. Check: python tools/daocheck.py <this file>

class CResGFF {
public:
    virtual ~CResGFF();
    char pad0[0xac];
    unsigned int FindFieldIndex(void* structHandle, char* label);
    void* GetStructField(void* structHandle, unsigned int index);
    unsigned int ReadFieldDWORD(void* structRef, char* label, int* success, unsigned int defaultValue);
};

// FUNCTION: 0x00A36FE0
unsigned int CResGFF::ReadFieldDWORD(void* structRef, char* label, int* success, unsigned int defaultValue)
{
    if (structRef == 0 || label == 0) {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structRef, label);
    int* field = (int*)GetStructField(structRef, index);
    if (field != 0 && *field == 4) {
        *success = 1;
        return field[2];
    }
    *success = 0;
    return defaultValue;
}
