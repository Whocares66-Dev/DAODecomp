#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPopObject(int* out);
    int RunScript(std::wstring* script, int objectId, bool flag, int extra);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int EXECUTESCRIPT(int, int);
};

// FUNCTION: 0x00653DE0
int ScriptCommand::EXECUTESCRIPT(int, int)
{
    std::wstring name;
    int objectId;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    std::wstring copy(name);
    unsigned int found = g_clientExoApp->GetGameObjectById(objectId);
    if (found != 0)
        g_pVirtualMachine->RunScript(&copy, objectId, true, -1);
    else
        g_pVirtualMachine->RunScript(&copy, -1, false, -1);
    return 0;
}
