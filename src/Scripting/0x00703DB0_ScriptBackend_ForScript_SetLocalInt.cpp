class ScriptVariableTable {
public:
    void* FindOrCreateVariable(const void* name, int type, int create);
};

namespace Stub {
    bool ReturnFalse();
}

class ScriptBackend {
public:
    void ForScript_SetLocalInt(const void* key, int value, int create, bool flag);
};

// FUNCTION: 0x00703DB0
void ScriptBackend::ForScript_SetLocalInt(const void* key, int value, int create, bool flag)
{
    void* var = ((ScriptVariableTable*)this)->FindOrCreateVariable(key, 1, create);
    if (var != 0) {
        *(int*)((char*)var + 0xc) = value;
        if (flag) {
            *((char*)var + 0x10) = 1;
        }
    } else {
        Stub::ReturnFalse();
    }
}
