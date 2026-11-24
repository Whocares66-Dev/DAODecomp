#include "ECBase/ECString.h"


namespace Stub {
bool ReturnFalse();
}

struct ScriptVariable {
    int pad0[3];
    const ECBase::ECString* value;
};

class ScriptVariableTable {
public:
    ScriptVariable* FindVariable(const void* key, unsigned char variableType);
    ECBase::ECString ForScript_GetLocalResource(const void* key);
};

// FUNCTION: 0x00703370
ECBase::ECString ScriptVariableTable::ForScript_GetLocalResource(const void* key)
{

    ECBase::ECString result;

    ScriptVariable* v = FindVariable(key, 12);
    if (v) {
        const ECBase::ECString* src = v->value;
        result = *src;
    } else {
        Stub::ReturnFalse();
    }
    return result;
}

