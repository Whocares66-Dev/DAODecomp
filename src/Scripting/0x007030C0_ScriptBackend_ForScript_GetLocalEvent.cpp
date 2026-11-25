#include "ScriptVariableTable.h"
class CScriptEvent {
public:
    int pad0[0x50 / 4];
    CScriptEvent();
    CScriptEvent(const CScriptEvent& other);
};



class ScriptBackend {
public:
    CScriptEvent* ForScript_GetLocalEvent(const void* key);
};

// FUNCTION: 0x007030C0
CScriptEvent* ScriptBackend::ForScript_GetLocalEvent(const void* key)
{
    void* var = ((ScriptVariableTable*)this)->FindVariable((ScriptVariableKey *)key, 8);
    return var ? new CScriptEvent(**(const CScriptEvent**)((char*)var + 0xc)) : new CScriptEvent();
}
