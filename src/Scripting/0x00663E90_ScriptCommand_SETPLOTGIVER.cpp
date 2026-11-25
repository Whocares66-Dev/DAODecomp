#include "CVirtualMachine.h"
#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)





class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETPLOTGIVER(int, int);
};

// FUNCTION: 0x00663E90
int ScriptCommand::SETPLOTGIVER(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CGameObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        int* vt = *(int**)o;
        ((void (__thiscall*)(CGameObject*, bool))vt[98])(o, value != 0);
    }
    return 0;
}
