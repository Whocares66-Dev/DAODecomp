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
    int GETSTRINGLENGTH(int commandId, int argumentCount);
};

// FUNCTION: 0x006D5060
int ClientScriptCommand::GETSTRINGLENGTH(int commandId, int argumentCount)
{
    std::wstring s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPushInteger(s.size) == 0)
        return -0x27e;
    return 0;
}
