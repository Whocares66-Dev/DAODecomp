#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "GUI/GUILoading.h"
#include "LocString.h"
#include "CRules.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

extern CRules* g_rules;

// FUNCTION: 0x00660EE0
int ScriptCommand::SETLOADHINT(int, int argc)
{
    int tableId;
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    tableId = 0xce;
    if (argc >= 2) {
        if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
            return -639;
    }
    GUI::GUILoading* backend = static_cast<GUI::GUILoading*>(g_clientExoApp->guiSystem->Scene(0xe));
    if (backend == 0)
        return 0;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* t = store->FindTable(tableId);
    if (t == 0)
        return 0;
    if (t->GetIntByRowId(a, 0x406341be, &argc)) {
        backend->ForScript_SetLoadHint(&LocString(argc));
    }
    return 0;
}
