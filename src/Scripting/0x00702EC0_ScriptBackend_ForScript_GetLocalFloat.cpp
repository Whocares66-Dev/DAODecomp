#include "ScriptVariableTable.h"
#include "Stub.h"



class ScriptBackend {
public:
    float ForScript_GetLocalFloat(const void* key);
};

// FUNCTION: 0x00702EC0
float ScriptBackend::ForScript_GetLocalFloat(const void* key)
{
    volatile float result = 0.0f;
    ScriptVariableTable* table = (ScriptVariableTable*)this;
    void* var = table->FindVariable((ScriptVariableKey *)key, 2);
    if (var != 0) {
        result = *(float*)((char*)var + 0xc);
        return result;
    }
    Stub::ReturnFalse();
    return result;
}
