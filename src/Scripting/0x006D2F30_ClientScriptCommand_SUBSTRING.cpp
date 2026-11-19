#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& s);
    wstring substr(unsigned pos, unsigned count) const;
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* s);
    int StackPopInteger(int* out);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int SUBSTRING(int id, int nArgs);
};

// FUNCTION: 0x006D2F30
int ClientScriptCommand::SUBSTRING(int id, int nArgs)
{
    std::wstring source;
    std::wstring result;
    if (g_VirtualMachine->StackPopString(&source) == 0)
        return -0x27f;
    int start;
    if (g_VirtualMachine->StackPopInteger(&start) == 0)
        return -0x27f;
    int length;
    if (g_VirtualMachine->StackPopInteger(&length) == 0)
        return -0x27f;
    result = source.substr(start, length);
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return -0x27e;
    return 0;
}
