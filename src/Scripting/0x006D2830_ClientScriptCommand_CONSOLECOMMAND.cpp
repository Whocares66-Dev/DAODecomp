#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

namespace Console {
class Console {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual std::wstring* Convert(const std::wstring& s, int flag);
    static Console* Get();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* s);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int CONSOLECOMMAND(int commandId, int parameterCount);
};

// FUNCTION: 0x006D2830
int ClientScriptCommand::CONSOLECOMMAND(int commandId, int parameterCount)
{
    std::wstring popped;
    std::wstring result;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return -0x27f;
    Console::Console* console = Console::Console::Get();
    result = *console->Convert(popped, 0);
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return -0x27e;
    return 0;
}
