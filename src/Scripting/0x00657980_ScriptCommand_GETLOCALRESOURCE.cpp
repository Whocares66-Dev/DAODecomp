#include "ScriptVariableTable.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "Stub.h"
#include <windows.h>
#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)


#include "CClientExoApp.h"
#include "CGameObject.h"


// FUNCTION: 0x00657980
int ScriptCommand::GETLOCALRESOURCE(int, int)
{
    int id;
    unsigned int keyStorage[2];
    ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
    ECBase::ECString name;
    ECBase::ECString result;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    ScriptVariableTable* sb;
    if (obj == 0) {
        sb = 0;
    } else if (obj->typeId == 4) {
        int base = obj->vf08();
        sb = (ScriptVariableTable*)(base + 0x260);
    } else if (obj->typeId == 3) {
        int base = obj->vf1C();
        sb = (ScriptVariableTable*)(base + 0x394);
    } else if (obj->vf18() == 0) {
        sb = 0;
    } else {
        int base = obj->vf18();
        sb = (ScriptVariableTable*)(base + 0x2e0);
    }
    if (sb) {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        result = sb->ForScript_GetLocalResource(&key);
    }
    if (g_pVirtualMachine->StackPushResource(&result) == 0)
        return -638;
    return 0;
}

