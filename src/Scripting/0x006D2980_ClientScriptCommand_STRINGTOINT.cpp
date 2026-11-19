#include <windows.h>

namespace std {
class wstring {
public:
    int pad0[1];
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } u;
    unsigned int size;
    unsigned int res;
    wstring();
    ~wstring();
};
}

class ScriptBackend {
public:
    int ForScript_StringToInt();
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ScriptCommand {
public:
    int StringToInt(int, int);
};

// FUNCTION: 0x006D2980
int ScriptCommand::StringToInt(int, int)
{
    std::wstring s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -639;
    int v = ((ScriptBackend*)&s)->ForScript_StringToInt();
    if (g_VirtualMachine->StackPushInteger(v) == 0)
        return -638;
    return 0;
}
