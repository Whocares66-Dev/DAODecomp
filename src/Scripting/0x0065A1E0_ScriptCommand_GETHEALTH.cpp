#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

// CCObject extends the verified base with the health virtual at slot 72.
#include "CCObject.h"


class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0065A1E0
int ScriptCommand::GETHEALTH(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int health = -1;
    CGameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        health = static_cast<CCObject*>(obj)->GetHealth();
    return g_pVirtualMachine->StackPushInteger(health) != 0 ? 0 : -638;
}
