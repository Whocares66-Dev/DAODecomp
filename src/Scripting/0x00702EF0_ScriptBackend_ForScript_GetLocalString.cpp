#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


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
