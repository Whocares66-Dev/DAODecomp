namespace Stub {
    bool ReturnFalse();
}

class ScriptVariableTable {
public:
    void* FindOrCreateVariable(void* name, int type, int create);
};

class ScriptBackend {
public:
    void ForScript_SetLocalObject(void* name, int value, int create, bool flag);
};

// FUNCTION: 0x00703E70
void ScriptBackend::ForScript_SetLocalObject(void* name, int value, int create, bool flag)
{
    void* v = ((ScriptVariableTable*)this)->FindOrCreateVariable(name, 4, create);
    if (v != 0) {
        ((int*)v)[3] = value;
        if (flag) {
            ((unsigned char*)v)[0x10] = 1;
        }
    } else {
        Stub::ReturnFalse();
    }
}
