class CResGFF {
public:
    virtual ~CResGFF();
    unsigned char ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned char defaultValue);
    void* GetStructField(unsigned int* structHandle, unsigned int index);
    unsigned int FindFieldIndex(unsigned int* structHandle, char* label);
};

// FUNCTION: 0x00A36E90
unsigned char CResGFF::ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned char defaultValue)
{
    if (structHandle == 0 || label == 0) {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int* piVar1 = (int*)GetStructField(structHandle, index);
    if (piVar1 != 0 && *piVar1 == 0) {
        *success = 1;
        return (unsigned char)piVar1[2];
    }
    *success = 0;
    return defaultValue;
}
