// Candidate for 0x00702FE0 ScriptBackend::ForScript_GetLocalLocation.

#include "CScriptLocation.h"  // verified class header (tools/adopt.py)
struct ScriptLocValue {
    float unk0, unk4, unk8;
    int unkC;
    float unk10, unk14, unk18;
    int unk1C;
    int unk20;
};

class ScriptVariableTable {
public:
    void* FindVariable(const void* key, unsigned char variableType);
};

class ScriptBackend {
public:
    int pad0[1];
    void* ForScript_GetLocalLocation(const void* key);
};

// FUNCTION: 0x00702FE0
void* ScriptBackend::ForScript_GetLocalLocation(const void* key)
{
    void* v = ((ScriptVariableTable*)this)->FindVariable(key, 5);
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
