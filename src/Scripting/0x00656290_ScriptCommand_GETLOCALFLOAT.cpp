#include "CClientExoApp.h"
#include "CGameObject.h"
#include "ScriptVariableTable.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ScriptVariableKey.h"


extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x00656290
int ScriptCommand::GETLOCALFLOAT(int, int)
{
    union { ScriptVariableKey* alignment; unsigned char bytes[sizeof(ScriptVariableKey)]; } keyStorage;
    ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(&keyStorage);
    float value;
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

    value = 0.0f;
    if (backend != 0) {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        value = backend->ForScript_GetLocalFloat(&key);
    }

    if (g_pVirtualMachine->StackPushFloat(value) == 0)
        return -638;
    return 0;
}
