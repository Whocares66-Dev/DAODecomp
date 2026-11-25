#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
// CRules.h still embeds the shorter C2DASource declaration.
#include "C2DASource.h"
#include <windows.h>
// Complete the store interface locally with the signature from 0x004E0590.
#define LoadEnvironmentTables() LoadEnvironmentTables(); void* FindTableByName(void* name)
#include "CRules.h"
#undef LoadEnvironmentTables
#include "StdWString.h"
extern CRules* g_rules;



// FUNCTION: 0x006D6FD0
int ClientScriptCommand::GETM2DAROWS(int commandId, int argumentCount)
{
    int tableId = -1;
    int value = 0;
    ECBase::ECString name;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return -0x27f;
    if (argumentCount > 1) {
        if (g_VirtualMachine->StackPopString(&name) == 0)
            return -0x27f;
    }
    C2DASource* table;
    if (tableId != -1)
        table = g_rules->gdaStore->FindTable(tableId);
    else {
        CRules* rules = g_rules;
        GdaStore* store = rules->gdaStore;
        table = static_cast<C2DASource*>(store->FindTableByName(&name));
    }
    if (table != 0) {
        // vf14 returns the row count in EAX in the game ABI.
        typedef int (__thiscall *RowCount)(C2DASource*);
        C2DASource* source =
            reinterpret_cast<C2DASource*>(table);
        value = (*reinterpret_cast<RowCount**>(source))[0x14 / sizeof(void*)](source);
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}
