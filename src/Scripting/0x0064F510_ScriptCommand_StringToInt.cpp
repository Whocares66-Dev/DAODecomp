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

class String {
public:
    int WideToLongSigned();
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int STRINGTOINT(int, int);
};

// FUNCTION: 0x0064F510
int ScriptCommand::STRINGTOINT(int, int)
{
    std::wstring s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    int v = ((String*)&s)->WideToLongSigned();
    if (g_pVirtualMachine->StackPushInteger(v) == 0)
        return -638;
    return 0;
}
