class ScriptVariableTable {
public:
    void* FindOrCreateVariable(void* name, int type, int create);
};

class ScriptBackend {
public:
    void ForScript_SetLocalPlayer(void* key, int value, int create, bool flag);
};

// FUNCTION: 0x00703F50
void ScriptBackend::ForScript_SetLocalPlayer(void* key, int value, int create, bool flag)
{
    unsigned char* var = (unsigned char*)((ScriptVariableTable*)this)->FindOrCreateVariable(key, 6, create);
    if (var) {
        *(int*)(var + 0xc) = value;
        if (flag) {
            var[0x10] = 1;
        }
    }
}
