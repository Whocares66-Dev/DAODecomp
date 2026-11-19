// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ over the whole listing (0x00..0x13a, ends in ret 8); score 4 is only the size line: packet/address library says 59 bytes but the original's code runs to 0x13b (epilogue + ret 8 are in this function), so the library size looks wrong. Winning shape: `if (StackPopString(&a)==0) return -639; if (StackPopInteger(&n)==0) return -639; b = ((ECBase::ECString*)&a)->Right(n); if (StackPushString(&b)==0) return -638; return 0;` (nested-if and && forms laid out the fail block wrong). a is declared std::wstring and cast to ECBase::ECString* because a derived ECString got its own generated dtor. NAME: 0x00650030 size 59 in address library probably cannot be right (function is 0x13b bytes).
#include <windows.h>

namespace std {
struct wstring {
    char pad[28];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
struct ECString {
    std::wstring Right(int n);
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPopInteger(int* out);
    int StackPushString(std::wstring* in);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int STRINGRIGHT(int, int);
};

// FUNCTION: 0x00650030
int ScriptCommand::STRINGRIGHT(int, int)
{
    std::wstring a;
    std::wstring b;
    int n;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    b = ((ECBase::ECString*)&a)->Right(n);
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return -638;
    return 0;
}
