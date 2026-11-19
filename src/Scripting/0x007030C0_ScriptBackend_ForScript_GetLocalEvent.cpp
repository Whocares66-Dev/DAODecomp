class CScriptEvent {
public:
    int pad0[0x50 / 4];
    CScriptEvent();
    CScriptEvent(const CScriptEvent& other);
};

class ScriptVariableTable {
public:
    void* FindVariable(const void* key, unsigned char variableType);
};

class ScriptBackend {
public:
    CScriptEvent* ForScript_GetLocalEvent(const void* key);
};

// FUNCTION: 0x007030C0
CScriptEvent* ScriptBackend::ForScript_GetLocalEvent(const void* key)
{
    void* var = ((ScriptVariableTable*)this)->FindVariable(key, 8);
    return var ? new CScriptEvent(**(const CScriptEvent**)((char*)var + 0xc)) : new CScriptEvent();
}
