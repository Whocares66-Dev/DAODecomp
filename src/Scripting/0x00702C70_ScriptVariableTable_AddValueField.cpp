#include <string>
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


namespace Gff4 {
class GenericRef {
public:
    int pad[2];
    void SetInt32(int value);
    void SetFloat(float value);
    void SetWideString(std::wstring value);
    void SetUInt32(unsigned int value);
};

class BlockRef {
public:
    void GetGenericRefField(GenericRef* out, unsigned int id);
};
}

class ScriptVariableTable {
public:
    static void __stdcall AddValueField(const void* record, void* saveStruct);
};

// FUNCTION: 0x00702C70
void __stdcall ScriptVariableTable::AddValueField(const void* record, void* saveStruct)
{
    Gff4::GenericRef ref;
    reinterpret_cast<Gff4::BlockRef*>(saveStruct)->GetGenericRefField(&ref, 0x426b);
    const unsigned char* r = (const unsigned char*)record;
    switch (r[8]) {
    case 1:
        ref.SetInt32(*(const int*)(r + 0xc));
        return;
    case 2:
        ref.SetFloat(*(const float*)(r + 0xc));
        return;
    case 3:
        ref.SetWideString(std::wstring(**(const std::wstring**)(r + 0xc)));
        return;
    case 4:
        ref.SetUInt32(*(const unsigned int*)(r + 0xc));
        return;
    case 12:
        ref.SetWideString(std::wstring(**(const std::wstring**)(r + 0xc)));
        return;
    }
}
