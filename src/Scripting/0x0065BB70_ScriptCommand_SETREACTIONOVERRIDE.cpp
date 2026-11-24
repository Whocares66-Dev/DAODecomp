#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETREACTIONOVERRIDE(int, int);
};

// FUNCTION: 0x0065BB70
int ScriptCommand::SETREACTIONOVERRIDE(int, int)
{
    unsigned int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CGameObject* p = g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        *reinterpret_cast<int*>(reinterpret_cast<unsigned char*>(p) + 0x3b8) = 1;
        *reinterpret_cast<int*>(reinterpret_cast<unsigned char*>(p) + 0x3bc) = value;
    }
    return 0;
}
