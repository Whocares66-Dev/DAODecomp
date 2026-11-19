class CGameEffect {
public:
    int pad0[0x7c / 4];
    CGameEffect(int flags);
    CGameEffect(const CGameEffect& other);
};

class ScriptVariableTable {
public:
    void* FindVariable(const void* key, unsigned char variableType);
};

class ScriptBackend {
public:
    int pad0[1];
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } u;
    unsigned int size;
    unsigned int res;
    CGameEffect* GetLocalEffect(const void* key);
};

struct ScriptVar {
    int pad0[3];
    CGameEffect* effect;
};

// FUNCTION: 0x00703210
CGameEffect* ScriptBackend::GetLocalEffect(const void* key)
{
    ScriptVar* v = (ScriptVar*)((ScriptVariableTable*)this)->FindVariable(key, 10);
    if (v)
        return new CGameEffect(*v->effect);
    return new CGameEffect(0);
}
