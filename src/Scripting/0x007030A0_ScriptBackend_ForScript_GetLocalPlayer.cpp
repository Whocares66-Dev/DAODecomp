class ScriptVariableTable {
public:
    void* FindVariable(const void* key, unsigned char variableType);
};

class ScriptBackend : public ScriptVariableTable {
public:
    unsigned int ForScript_GetLocalPlayer(const void* key);
};

// FUNCTION: 0x007030A0
unsigned int ScriptBackend::ForScript_GetLocalPlayer(const void* key)
{
    unsigned int result = 0;
    void* var = FindVariable(key, 6);
    if (var != 0) {
        result = *(unsigned int*)((char*)var + 0xc);
    }
    return result;
}
