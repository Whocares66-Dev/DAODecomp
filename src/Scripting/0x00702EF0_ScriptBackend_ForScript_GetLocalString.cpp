namespace std {
struct wstring {
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } u;
    unsigned int size;
    unsigned int res;
    unsigned int extra;
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
};
}

extern std::wstring g_emptyString;

struct ScriptVariable {
    char pad0[0xc];
    const std::wstring* value;
};

class ScriptVariableTable {
public:
    ScriptVariable* FindVariable(const void* key, unsigned char variableType);
};

namespace Stub { bool ReturnFalse(); }

class ScriptBackend {
public:
    char pad0[0x10];
    std::wstring ForScript_GetLocalString(const void* key);
};

// FUNCTION: 0x00702EF0
std::wstring ScriptBackend::ForScript_GetLocalString(const void* key)
{
    std::wstring tmp;
    volatile int dummy;
    ScriptVariableTable* table = (ScriptVariableTable*)this;
    ScriptVariable* v = table->FindVariable(key, 3);
    if (v) {
        return *v->value;
    }
    Stub::ReturnFalse();
    return g_emptyString;
}
