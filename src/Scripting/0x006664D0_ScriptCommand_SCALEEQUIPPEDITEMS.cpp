#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

class CCCreature {
public:
    void ForScript_ScaleEquippedItems(int level);
};

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006664D0
int ScriptCommand::SCALEEQUIPPEDITEMS(int, int)
{
    int level = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&level) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        if (obj->GetCreature() != 0)
            reinterpret_cast<CCCreature*>(obj->GetCreature())->ForScript_ScaleEquippedItems(level);
    }
    return 0;
}
