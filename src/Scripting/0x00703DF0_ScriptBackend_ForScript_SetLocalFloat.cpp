namespace Stub {
bool ReturnFalse();
}

class ScriptVariableTable {
public:
    void * FindOrCreateVariable(void* name, int type, int create);
};

class ScriptBackend {
public:
    void ForScript_SetLocalFloat(const void* key, int value, int create, bool flag);
};

// FUNCTION: 0x00703DF0
void ScriptBackend::ForScript_SetLocalFloat(const void* key, int value, int create, bool flag)
{
    void* var = reinterpret_cast<ScriptVariableTable*>(this)->FindOrCreateVariable((void*)key, 2, create);
    if (var != 0) {
        *(int*)((char*)var + 0xc) = value;
        if (flag) {
            *((char*)var + 0x10) = 1;
        }
    } else {
        Stub::ReturnFalse();
    }
}
