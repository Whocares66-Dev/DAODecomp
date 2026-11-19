#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad0[10];
    int size;
    int pad1;
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int ISSTRINGEMPTY(int, int);
};

// FUNCTION: 0x00657D80
int ScriptCommand::ISSTRINGEMPTY(int, int)
{
    std::wstring s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    CVirtualMachine* vm = g_pVirtualMachine;
    int empty = (s.size == 0);
    if (vm->StackPushInteger(empty) == 0)
        return -638;
    return 0;
}
