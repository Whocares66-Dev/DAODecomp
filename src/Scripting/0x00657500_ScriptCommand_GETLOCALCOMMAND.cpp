#include "ScriptVariableTable.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "Stub.h"
#include <windows.h>
#include "ScriptVariableKey.h"


#include "CClientExoApp.h"
#include "CGameObject.h"


// FUNCTION: 0x00657500
int ScriptCommand::GETLOCALCOMMAND(int, int)
{
    int obj;
    struct {
        wchar_t keyStorage[4];
        ECBase::ECString name;
    } locals;
    ScriptVariableKey& key = *(ScriptVariableKey*)locals.keyStorage;
    ECBase::ECString& name = locals.name;
    ScriptVariableTable* sb = 0;
    Command* b = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    CGameObject* go = g_clientExoApp->GetGameObjectById(obj);
    if (go != 0) {
        if (go->typeId == 4) {
            char* p = (char*)go->vf08();
            sb = (ScriptVariableTable*)(p + 0x260);
        } else if (go->typeId == 3) {
            char* p = (char*)go->vf1C();
            sb = (ScriptVariableTable*)(p + 0x394);
        } else {
            if (go->vf18() != 0)
            {
                char* p = (char*)go->vf18();
                sb = (ScriptVariableTable*)(p + 0x2e0);
            }
        }
        if (sb != 0) {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b = sb->ForScript_GetLocalCommand(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, b) == 0)
        return -638;
    return 0;
}
