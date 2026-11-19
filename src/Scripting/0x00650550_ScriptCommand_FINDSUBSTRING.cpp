#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    int find(const wstring& sub, unsigned pos) const;
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int FINDSUBSTRING(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00650550
int ScriptCommand::FINDSUBSTRING(int, int)
{
    std::wstring haystack;
    std::wstring needle;
    int pos;
    if (g_pVirtualMachine->StackPopString(&haystack) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&needle) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&pos) == 0)
        return -639;
    int r = haystack.find(needle, pos);
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return -638;
    return 0;
}
