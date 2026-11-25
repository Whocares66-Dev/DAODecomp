#include "CVirtualMachine.h"
#include <windows.h>
#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();





class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};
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
    if (g_pVirtualMachine->StackPopString((ECBase::ECString *)&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    std::wstring copy(name);
    unsigned int found = g_clientExoApp->GetGameObjectById(objectId);
    if (found != 0)
        g_pVirtualMachine->RunScript((ECBase::ECString *)&copy, objectId, true, -1);
    else
        g_pVirtualMachine->RunScript((ECBase::ECString *)&copy, -1, false, -1);
    return 0;
}
