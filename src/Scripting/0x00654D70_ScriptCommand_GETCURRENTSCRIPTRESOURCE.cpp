// best attempt, score 4 (0 = match), Claude Haiku 5.5: NAME: 0x004C3420 std::operator+ cannot be right because the bytes need it as a thiscall member of std::wstring (ecx = the name, sret and ".ncs" pushed, ret 8); a free std::operator+(const wstring&, const wchar_t*) gives 136 differing bytes (lhs pushed, not ecx). Candidate is 0 bytes differ; only the callee name differs (declared as wstring::operator+). Match shape: name ptr taken as std::wstring* name = &vm->scripts[vm->nestingLevel].name; then std::wstring resource(std::wstring(*name + L".ncs")); the explicit temporary gives the separate temp slot and copy ctor, and the pointer local fixes the vm/this load order.
#include <windows.h>

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    wstring operator+(const wchar_t* s) const;
};
}

struct VMScript {
    std::wstring name;
    int pad[(0x240 - 0x1c) / 4];
};

class CVirtualMachine {
public:
    int pad0[0x64 / 4];
    int nestingLevel;
    int pad1[(0x288 - 0x68) / 4];
    VMScript scripts[1];
    int StackPushResource(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETCURRENTSCRIPTRESOURCE(int, int);
};

// FUNCTION: 0x00654D70
int ScriptCommand::GETCURRENTSCRIPTRESOURCE(int, int)
{
    std::wstring* name = &g_pVirtualMachine->scripts[g_pVirtualMachine->nestingLevel].name;
    std::wstring resource(std::wstring(*name + L".ncs"));
    if (g_pVirtualMachine->StackPushResource(&resource) == 0)
        return -638;
    return 0;
}
