#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)



class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0065BBE0
int ScriptCommand::RESETREACTION(int, int)
{
    int object;
    if (g_pVirtualMachine->StackPopObject(&object) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetObjectById(object);
    if (obj != 0) {
        *reinterpret_cast<int*>(reinterpret_cast<char*>(obj) + 0x3B8) = 0;
        *reinterpret_cast<int*>(reinterpret_cast<char*>(obj) + 0x3BC) = 0;
    }
    return 0;
}
