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

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int STRINGTOINT(int id, int nArgs);
};

// FUNCTION: 0x006D2980
int ClientScriptCommand::STRINGTOINT(int id, int nArgs)
{
    std::wstring s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -639;
    int v = ((String*)&s)->WideToLongSigned();
    if (g_VirtualMachine->StackPushInteger(v) == 0)
        return -638;
    return 0;
}
