class CGameEffect {
public:
    CGameEffect(const CGameEffect& other);
    CGameEffect(int zero);
    int pad0[0x7c / 4];
};

class ScriptVariable {
public:
    int pad0[3];
    CGameEffect* ref;
};

class ScriptVariableTable {
public:
    ScriptVariable* FindVariable(const void* key, unsigned char variableType);
};

class ScriptBackend {
public:
    void* ForScript_GetLocalItemProperty(const void* name);
};

// FUNCTION: 0x007032C0
void* ScriptBackend::ForScript_GetLocalItemProperty(const void* name)
{
    ScriptVariable* v = ((ScriptVariableTable*)this)->FindVariable(name, 0x0b);
    if (v != 0) {
        return new CGameEffect(*v->ref);
    }
    return new CGameEffect(0);
}
