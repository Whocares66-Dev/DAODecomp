#include <new>

namespace std {
class wstring {
public:
    int pad0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    int length;
    unsigned capacity;
};
}

class ScriptVariableKey {
public:
    ScriptVariableKey(void* table, wchar_t* name, int mode);
    void* ScriptVariableKey_wstring(void* table, std::wstring* name_wstring, int mode);
};

// FUNCTION: 0x004E8960
void* ScriptVariableKey::ScriptVariableKey_wstring(void* table, std::wstring* name_wstring, int mode)
{
    wchar_t* name;
    if (name_wstring->capacity >= 8) {
        name = name_wstring->ptr;
    } else {
        name = name_wstring->buf;
    }
    this->ScriptVariableKey::ScriptVariableKey(table, name, mode);
    return this;
}
