#include <string.h>

namespace std {
class string {
public:
    ~string();
    const char* c_str() const {
        return 0x10 <= (unsigned int)pad[6] ? (const char*)pad[1] : (const char*)(pad + 1);
    }
    int pad[7];
};
class wstring {
public:
    int pad0[5];
    unsigned int len;   // +0x14
    int pad1;
    string FUN_004C3AE0() const;
};
}

class CResGFF {
public:
    virtual ~CResGFF();
    int pad0[13];
    int unk38;
    int pad1[9];
    int unk60;
    int pad2[19];
    int unkB0;

    void GrowBuffers();
    void* AddField(void* structRef, char* label, unsigned int type);
    unsigned int FindFieldIndex(void* structRef, char* label);
    void* GetStructField(void* structRef, unsigned int index);
    void* AllocFieldData(int oldOffset, unsigned int oldSize, int newSize);
    int WriteFieldCExoString(void* structRef, const std::wstring& value, char* label);
};

// FUNCTION: 0x00A379D0
int CResGFF::WriteFieldCExoString(void* structRef, const std::wstring& value, char* label)
{
    if (structRef == 0 || label == 0) {
        return 0;
    }
    if (unk60 != 0) {
        GrowBuffers();
    }
    void* f;
    if (unkB0 == 0 || (f = GetStructField(structRef, FindFieldIndex(structRef, label))) == 0) {
        f = AddField(structRef, label, 10);
        if (f == 0) {
            return 0;
        }
    }
    unsigned int count = value.len;
    unsigned int* data = (unsigned int*)AllocFieldData(-1, 0, count + 4);
    if (data == 0) {
        return 0;
    }
    ((int*)f)[2] = (int)data - unk38;
    *data++ = count;
    memcpy(data,value.FUN_004C3AE0().c_str(), count);
    return 1;
}
