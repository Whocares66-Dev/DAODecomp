#include "ScriptVariableTable.h"
// Candidate for 0x00702FB0 ScriptBackend::ForScript_GetLocalObject. Check: python tools/daocheck.py <this file>

namespace Stub { bool ReturnFalse(); }

extern int DAT_00B5940C;



class ScriptBackend {
public:
    int ForScript_GetLocalObject(const void* key);
};

// FUNCTION: 0x00702FB0
int ScriptBackend::ForScript_GetLocalObject(const void* key)
{
    int g = DAT_00B5940C;
    void* v = ((ScriptVariableTable*)this)->FindVariable((ScriptVariableKey *)key, 4);
    if (v != 0) {
        return *(int*)((char*)v + 0xc);
    }
    Stub::ReturnFalse();
    return g;
}
