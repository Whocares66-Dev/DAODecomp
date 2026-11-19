#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class String {
public:
    std::wstring* ToUpperAscii(std::wstring* out);
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int STRINGUPPERCASE(int, int);
};

// FUNCTION: 0x0064FE30
int ScriptCommand::STRINGUPPERCASE(int, int)
{
    std::wstring src;
    std::wstring dst;
    if (g_pVirtualMachine->StackPopString(&src) == 0)
        return -639;
    ((String*)&src)->ToUpperAscii(&dst);
    if (g_pVirtualMachine->StackPushString(&dst) == 0)
        return -638;
    return 0;
}
