// Candidate for 0x00A36960 CResGFF::GetStructType.

class CResGFF {
public:
    void* GetStructEntry(unsigned int* structHandle);
    unsigned int GetStructType(unsigned int* structHandle);
};

// FUNCTION: 0x00A36960
unsigned int CResGFF::GetStructType(unsigned int* structHandle)
{
    unsigned int* entry = (unsigned int*)GetStructEntry(structHandle);
    if (entry == 0) {
        return 0xffffffff;
    }
    return *entry;
}
