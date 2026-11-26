#include "ScriptVariableTable.h"
#include <string>
#include "CScriptLocation.h"  // verified class header (tools/adopt.py)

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

struct ScriptLocValue {
    float unk0, unk4, unk8;
    int unkC;
    float unk10, unk14, unk18;
    int unk1C;
    int unk20;
};



class ScriptBackend {
public:
    int pad0[1];
    void* ForScript_GetLocalLocation(const void* key);
};

// From src/Scripting/0x00702C70_ScriptVariableTable_AddValueField.cpp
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

// From src/Scripting/0x00702FE0_ScriptVariableTable_ForScript_GetLocalLocation.cpp
// FUNCTION: 0x00702FE0
void* ScriptBackend::ForScript_GetLocalLocation(const void* key)
{
    void* v = ((ScriptVariableTable*)this)->FindVariable((ScriptVariableKey *)key, 5);
    if (v != 0) {
        CScriptLocation* result = (CScriptLocation*)operator new(sizeof(CScriptLocation));
        if (result) {
            ScriptLocValue* s = *(ScriptLocValue**)((char*)v + 0xc);
            result->position.x = s->unk0;
            result->position.y = s->unk4;
            result->position.z = s->unk8;
            result->orientation.x = s->unk10;
            result->orientation.y = s->unk14;
            result->orientation.z = s->unk18;
            result->area = s->unk20;
            return result;
        }
        return 0;
    }
    return new CScriptLocation;
}
