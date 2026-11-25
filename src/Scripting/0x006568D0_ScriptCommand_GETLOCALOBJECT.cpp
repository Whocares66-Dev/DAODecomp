#include "CClientExoApp.h"
#include "CGameObject.h"
#include "ScriptVariableTable.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)

extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x006568D0
int ScriptCommand::GETLOCALOBJECT(int, int)
{
    unsigned int keyStorage[2];
    ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
    int value;
    int objId;
    ECBase::ECString name;

    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;

    ScriptVariableTable* backend = 0;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        if (obj->typeId == 4) {
            int base = obj->vf08();
            backend = (ScriptVariableTable*)(base + 0x260);
        } else if (obj->typeId == 3) {
            int base = obj->vf1C();
            backend = (ScriptVariableTable*)(base + 0x394);
        } else {
            if (obj->vf18() != 0) {
                int base = obj->vf18();
                backend = (ScriptVariableTable*)(base + 0x2e0);
            }
        }
    }

    value = -1;
    if (backend != 0) {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        value = backend->ForScript_GetLocalObject(&key);
    }

    if (g_pVirtualMachine->StackPushObject(value) == 0)
        return -638;
    return 0;
}
