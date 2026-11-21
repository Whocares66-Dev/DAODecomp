namespace std {
class wstring {
public:
    union { wchar_t* ptr; wchar_t buf[8]; } u; unsigned int size, res, extra;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace Stub {
bool ReturnFalse();
}

struct ScriptVariable {
    int pad0[3];
    const std::wstring* value;
};

class ScriptVariableTable {
public:
    ScriptVariable* FindVariable(const void* key, unsigned char variableType);
    std::wstring ForScript_GetLocalResource(const void* key);
};

// FUNCTION: 0x00703370
std::wstring ScriptVariableTable::ForScript_GetLocalResource(const void* key)
{

    std::wstring result;

    ScriptVariable* v = FindVariable(key, 12);
    if (v) {
        const std::wstring* src = v->value;
        result = *src;
    } else {
        Stub::ReturnFalse();
    }
    return result;
}

