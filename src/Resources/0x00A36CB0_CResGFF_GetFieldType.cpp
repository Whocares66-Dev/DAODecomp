// Candidate for 0x00A36CB0 CResGFF::GetFieldType.

class CResGFF {
public:
    void* GetStructField(void* structHandle, unsigned int index);
    unsigned int FindFieldIndex(void* structHandle, char* label);
    int GetFieldType(void* structRef, unsigned int label, int index);
};

// FUNCTION: 0x00A36CB0
int CResGFF::GetFieldType(void* structRef, unsigned int label, int index)
{
    if (label != 0) {
        index = FindFieldIndex(structRef, (char*)label);
    }
    int* field = (int*)GetStructField(structRef, index);
    if (field == 0) {
        return -1;
    }
    return *field;
}
