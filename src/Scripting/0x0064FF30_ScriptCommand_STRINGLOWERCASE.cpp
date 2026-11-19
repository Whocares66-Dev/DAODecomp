#include <windows.h>

namespace std {
struct wstring {
    char pad[28];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class ScriptBackend {
public:
    void ForScript_StringLowerCase(std::wstring* out);
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPushString(std::wstring* in);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int STRINGLOWERCASE(int, int);
};

// FUNCTION: 0x0064FF30
int ScriptCommand::STRINGLOWERCASE(int, int)
{
    std::wstring a;
    std::wstring b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    ((ScriptBackend*)&a)->ForScript_StringLowerCase(&b);
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return -638;
    return 0;
}
