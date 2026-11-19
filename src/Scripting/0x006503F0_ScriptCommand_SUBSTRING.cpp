#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring substr(unsigned pos, unsigned count) const;
    wstring& operator=(const wstring& other);
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
    int StackPushString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int RANDOM(int, int);
    int SUBSTRING(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006503F0
int ScriptCommand::SUBSTRING(int, int)
{
    std::wstring src;
    std::wstring dst;
    int pos;
    int count;
    if (g_pVirtualMachine->StackPopString(&src) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&pos) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&count) == 0)
        return -639;
    dst = src.substr(pos, count);
    if (g_pVirtualMachine->StackPushString(&dst) == 0)
        return -638;
    return 0;
}
