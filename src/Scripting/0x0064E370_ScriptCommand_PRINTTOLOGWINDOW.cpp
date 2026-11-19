#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int PRINTTOLOGWINDOW(int, int);
};

// FUNCTION: 0x0064E370
int ScriptCommand::PRINTTOLOGWINDOW(int, int argc)
{
    std::wstring msg;
    if (g_pVirtualMachine->StackPopString(&msg) == 0)
        return -639;
    std::wstring second;
    bool flag = true;
    if (argc >= 2) {
        if (g_pVirtualMachine->StackPopString(&second) == 0)
            return -639;
    }
    return 0;
}
