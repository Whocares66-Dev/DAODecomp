#include <string.h>

class CResGFF {
public:
    virtual ~CResGFF();
    unsigned int FindFieldIndex(void* structRef, char* label);
    void* GetStructField(void* structRef, unsigned int index);
    void* GetFieldDataPtr(void* fieldEntry, int* bytesLeft);
    void* ReadFieldVOID(void* structRef, void* buffer, unsigned int bufferSize, char* label, int* success, void* defaultValue);
};

// FUNCTION: 0x00A374F0
void* CResGFF::ReadFieldVOID(void* structRef, void* buffer, unsigned int bufferSize, char* label, int* success, void* defaultValue)
{
    if (structRef == 0 || label == 0 || buffer == 0) {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structRef, label);
    unsigned int* fieldEntry = (unsigned int*)GetStructField(structRef, index);
    if (fieldEntry == 0 || *fieldEntry != 0xd) {
        *success = 0;
        return defaultValue;
    }
    unsigned int bytesLeft;
    unsigned int* p = (unsigned int*)GetFieldDataPtr(fieldEntry, (int*)&bytesLeft);
    if (p == 0 || bytesLeft < 4) {
        *success = 0;
        return defaultValue;
    }
    unsigned int n = *p;
    if (bytesLeft < n + 4) {
        *success = 0;
        return defaultValue;
    }
    *success = 1;
    if (n >= bufferSize)
        n = bufferSize;
    memcpy(buffer, p + 1, n);
    return buffer;
}
