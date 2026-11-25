#include "GUI/GUISystem.h"
#include "CClientExoApp.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "GUI/GUIDeath.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"

extern CRules* g_rules;
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00660DC0
int ScriptCommand::SETDEATHHINT(int, int argc)
{
    int rowId = 0;
    if (g_pVirtualMachine->StackPopInteger(&rowId) == 0)
        return -639;
    int tableId = 0xcd;
    if (argc >= 2)
    {
        if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
            return -639;
    }
    GUI::GUIDeath* death = static_cast<GUI::GUIDeath*>(g_clientExoApp->guiSystem->Scene(0x13));
    if (death != 0)
    {
        GdaStore* store = g_rules->gdaStore;
        C2DASource* table = store->FindTable(tableId);
        if (table != 0)
        {
            if (table->GetIntByRowId(rowId, 0x406341be, &argc))
                death->deathHint.Set(LocString(argc));
        }
    }
    return 0;
}
