#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[10];
    int size;
    int unk1;
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPushInteger(int value);
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETSTRINGLENGTH(int, int);
};

// FUNCTION: 0x00657CC0
int ScriptCommand::GETSTRINGLENGTH(int, int)
{
    std::wstring s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPushInteger(s.size) == 0)
        return -638;
    return 0;
}
