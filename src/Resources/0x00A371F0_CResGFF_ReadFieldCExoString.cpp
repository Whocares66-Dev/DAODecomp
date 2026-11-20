// Candidate for 0x00A371F0 CResGFF::ReadFieldCExoString. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const char* s, unsigned int len);
};
}

class CResGFF {
public:
    virtual ~CResGFF();
    void* ReadFieldCExoString(void* result, void* structRef, char* label, int* success, void* defaultValue);
    unsigned int FindFieldIndex(void* structRef, char* label);
    void* GetStructField(void* structRef, unsigned int index);
    void* GetFieldDataPtr(void* fieldEntry, int* bytesLeft);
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
};

// FUNCTION: 0x00A371F0
void* CResGFF::ReadFieldCExoString(void* result, void* structRef, char* label, int* success, void* defaultValue)
{
    void* structHandle = *(void* volatile*)&structRef;
    volatile int tmp = 0;
    if (structHandle != 0 && label != 0) {
    unsigned int idx = FindFieldIndex(structHandle, label);
    int* fieldEntry = (int*)GetStructField(structHandle, idx);
    if (fieldEntry != 0 && *fieldEntry == 10) {
        unsigned int* puVar2 = (unsigned int*)GetFieldDataPtr(fieldEntry, (int*)&structRef);
        if (puVar2 != 0 && (unsigned int)structRef >= 4) {
            unsigned int len = *puVar2;
            if ((unsigned int)structRef < len + 4) {
                *success = 0;
                ((std::wstring*)result)->std::wstring::wstring(*(std::wstring*)defaultValue);
                return result;
            }
            *success = 1;
            ((ECBase::ECString*)result)->Assign((char*)(puVar2 + 1), len);
            return result;
        }
        *success = 0;
        ((std::wstring*)result)->std::wstring::wstring(*(std::wstring*)defaultValue);
        return result;
    }
    *success = 0;
    ((std::wstring*)result)->std::wstring::wstring(*(std::wstring*)defaultValue);
    return result;
    }
    *success = 0;
    ((std::wstring*)result)->std::wstring::wstring(*(std::wstring*)defaultValue);
    return result;
}
