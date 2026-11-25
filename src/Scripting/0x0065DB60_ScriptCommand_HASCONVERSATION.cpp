#include "CResRef.h"
#include "CClientExoApp.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)


extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0065DB60
int ScriptCommand::HASCONVERSATION(int, int)
{
    int result = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CGameObject* go = (CGameObject *)(g_clientExoApp->GetObjectById(obj));
    if (go != 0) {
        result = (reinterpret_cast<CResRef*>(reinterpret_cast<char*>(go) + 0x3d8)->IsNotEmpty() != 0);
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -638;
}
