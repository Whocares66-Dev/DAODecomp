#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "C2DASource.h"  // verified class header (tools/adopt.py)
// CRules.h embeds a shorter legacy C2DASource declaration.
#include "CRules.h"  // verified class header (tools/adopt.py)
extern CRules* g_rules;



// FUNCTION: 0x006D57E0
int ClientScriptCommand::GET2DAROWS(int commandId, int argumentCount)
{
    void* rows = 0;
    int tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = reinterpret_cast<C2DASource*>(store->FindTable(tableId));
    if (table != 0)
    {
        // vf14 returns the row count in this implementation despite its void declaration.
        typedef void* (__thiscall *RowCountMethod)(C2DASource*);
        rows = reinterpret_cast<RowCountMethod>((*reinterpret_cast<void***>(table))[5])(table);
    }
    int r = g_VirtualMachine->StackPushInteger((int)rows);
    return r != 0 ? 0 : -0x27e;
}
