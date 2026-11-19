#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    unsigned find(const wstring& s, unsigned pos) const;
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* s);
    int StackPopInteger(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int FINDSUBSTRING(int id, int nArgs);
};

// FUNCTION: 0x006D3270
int ClientScriptCommand::FINDSUBSTRING(int id, int nArgs)
{
    std::wstring haystack;
    std::wstring needle;
    int pos;
    if (g_VirtualMachine->StackPopString(&haystack) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&needle) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&pos) == 0)
        return -0x27f;
    int found = haystack.find(needle, pos);
    if (g_VirtualMachine->StackPushInteger(found) == 0)
        return -0x27e;
    return 0;
}
