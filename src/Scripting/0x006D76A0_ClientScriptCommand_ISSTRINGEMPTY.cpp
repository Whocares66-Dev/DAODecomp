#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wchar_t buf[8];
    int unk10;
    int size;
    int unk18;
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int ISSTRINGEMPTY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D76A0
int ClientScriptCommand::ISSTRINGEMPTY(int commandId, int argumentCount)
{
    std::wstring s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -0x27f;
    CVirtualMachine* vm = g_VirtualMachine;
    int empty = s.size == 0;
    if (vm->StackPushInteger(empty) == 0)
        return -0x27e;
    return 0;
}
