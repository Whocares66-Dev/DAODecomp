#include "CScriptEvent.h"
#include "ScriptVariableTable.h"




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
