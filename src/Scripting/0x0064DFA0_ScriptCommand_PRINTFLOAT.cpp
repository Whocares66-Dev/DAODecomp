#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, const wchar_t* format, ...);
}
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopFloat(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int PRINTFLOAT(int, int);
};

// FUNCTION: 0x0064DFA0
int ScriptCommand::PRINTFLOAT(int, int)
{
    float f;
    int args[3];
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return -639;
    if (args[1] < 0x12) {
        if (args[1] < 0)
            args[1] = 0;
    } else {
        args[1] = 0x12;
    }
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return -639;
    if (args[0] < 9) {
        if (args[0] < 0)
            args[0] = 0;
    } else {
        args[0] = 9;
    }
    if (g_pVirtualMachine->StackPopInteger(&args[2]) == 0)
        return -639;
    std::wstring s;
    if (args[2] == 0) {
        if (args[1] >= 10)
            ECBase::ECString::Format(&s, L"<PL> %%%2d.%02df\n", args[1], args[0]);
        else
            ECBase::ECString::Format(&s, L"<PL> %%%1d.%02df\n", args[1], args[0]);
    } else {
        if (args[1] >= 10)
            ECBase::ECString::Format(&s, L"<PL> PRINTFLOAT: %%%2d.%02df\n", args[1], args[0]);
        else
            ECBase::ECString::Format(&s, L"<PL> PRINTFLOAT: %%%1d.%02df\n", args[1], args[0]);
    }
    return 0;
}
