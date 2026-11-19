class ScriptVariableTable {
public:
    void * FindVariable(const void* key, unsigned char variableType);
};

namespace Stub {
    bool ReturnFalse();
}

class ScriptBackend : public ScriptVariableTable {
public:
    int ForScript_GetLocalInt(const void* key);
};

struct Var { int a, b, c, value; };

// FUNCTION: 0x00702E90
int ScriptBackend::ForScript_GetLocalInt(const void* key)
{
    int result = 0;
    Var* found = (Var*)FindVariable(key, 1);
    if (found) {
        result = found->value;
    } else {
        Stub::ReturnFalse();
    }
    return result;
}
