class CGameEffect {
public:
    char pad0[0x7c];
    CGameEffect(const CGameEffect& other);
    void* operator=(const void* source);
    ~CGameEffect() {}
};

class ScriptVariableTable {
public:
    void* FindOrCreateVariable(void* name, int type, int create);
};

class ScriptBackend {
public:
    ScriptVariableTable* vars;
    void ForScript_SetLocalEffect(void* name, CGameEffect* value, int create, bool flag);
};

// FUNCTION: 0x007040C0
void ScriptBackend::ForScript_SetLocalEffect(void* name, CGameEffect* value, int create, bool flag)
{
    char* var = (char*)((ScriptVariableTable*)this)->FindOrCreateVariable(name, 10, create);
    if (var) {
        CGameEffect* cur = *(CGameEffect**)(var + 0xc);
        if (cur == 0) {
            *(CGameEffect**)(var + 0xc) = new CGameEffect(*value);
        } else {
            cur->operator=(value);
        }
        if (flag) {
            *(unsigned char*)(var + 0x10) = 1;
        }
    }
}
