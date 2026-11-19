#include <windows.h>

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    std::wstring Left(int n);
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int STRINGLEFT(int, int);
};

// FUNCTION: 0x00650170
int ScriptCommand::STRINGLEFT(int, int)
{
    std::wstring s;
    std::wstring r;
    int n;
    if (!g_pVirtualMachine->StackPopString(&s))
        return -639;
    if (!g_pVirtualMachine->StackPopInteger(&n))
        return -639;
    r = ((ECBase::ECString*)&s)->Left(n);
    if (!g_pVirtualMachine->StackPushString(&r))
        return -638;
    return 0;
}
