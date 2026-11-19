class CGameEffect {
public:
    CGameEffect(const CGameEffect& other);
    void* operator=(const void* source);
    int pad0[0x7c / 4];
};

class ScriptVariableTable {
public:
    void* FindOrCreateVariable(void* name, int type, int create);
};

class ScriptBackend {
public:
    int pad0[1];
    void ForScript_SetLocalItemProperty(void* name, void* value, int create, unsigned char flag);
};

// FUNCTION: 0x00704160
void ScriptBackend::ForScript_SetLocalItemProperty(void* name, void* value, int create, unsigned char flag)
{
    unsigned char* var = (unsigned char*)((ScriptVariableTable*)this)->FindOrCreateVariable(name, 0xb, create);
    if (var != 0) {
        if (*(CGameEffect**)(var + 0xc) == 0) {
            *(CGameEffect**)(var + 0xc) = new CGameEffect(*(const CGameEffect*)value);
        } else {
            (*(CGameEffect**)(var + 0xc))->operator=(value);
        }
        if (flag != 0) {
            var[0x10] = 1;
        }
    }
}
