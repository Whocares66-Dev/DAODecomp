#include <string.h>

class ResRef {
public:
    void* Set(const char* name, unsigned int length);
};

class CResGFF {
public:
    virtual ~CResGFF();
    unsigned int FindFieldIndex(void* structRef, char* label);
    void* GetStructField(void* structRef, unsigned int index);
    void* GetFieldDataPtr(void* fieldEntry, int* bytesLeft);
    ResRef* ReadFieldCResRef(ResRef* result, void* structRef, char* label, int* success, void* defaultValue);
};

// FUNCTION: 0x00A37130
ResRef* CResGFF::ReadFieldCResRef(ResRef* result, void* structRef, char* label, int* success, void* defaultValue)
{
    if (structRef == 0 || label == 0) {
        *success = 0;
        goto copy;
    }
    {
        unsigned int index = FindFieldIndex(structRef, label);
        void* fieldEntry = GetStructField(structRef, index);
        if (fieldEntry == 0 || *(int*)fieldEntry != 0xb) {
            *success = 0;
            goto copy;
        }
        unsigned int bytesLeft;
        unsigned char* p = (unsigned char*)GetFieldDataPtr(fieldEntry, (int*)&bytesLeft);
        if (p == 0 || bytesLeft < 1) {
            *success = 0;
            goto copy;
        }
        unsigned char length = *p;
        unsigned int left = bytesLeft;
        *(unsigned char*)&bytesLeft = length;
        if (left < (unsigned int)length + 1) {
            *success = 0;
            goto copy;
        }
        *success = 1;
        result->Set((const char*)(p + 1), bytesLeft);
        return result;
    }
copy:
    memcpy(result, defaultValue, 0x41);
    return result;
}
