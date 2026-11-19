// Candidate for 0x00702FE0 ScriptBackend::ForScript_GetLocalLocation.

struct ScriptLocValue {
    float unk0, unk4, unk8;
    int unkC;
    float unk10, unk14, unk18;
    int unk1C;
    int unk20;
};

class CScriptLocation {
public:
    float unk0, unk4, unk8;
    int unkC;
    float unk10, unk14, unk18;
    int unk1C;
    int unk20;
    char pad24[0x30 - 0x24];
    CScriptLocation();
    CScriptLocation(const ScriptLocValue* s) {
        unk0 = s->unk0;
        unk4 = s->unk4;
        unk8 = s->unk8;
        unk10 = s->unk10;
        unk14 = s->unk14;
        unk18 = s->unk18;
        unk20 = s->unk20;
    }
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
        return new CScriptLocation(*(ScriptLocValue**)((char*)v + 0xc));
    }
    return new CScriptLocation;
}
