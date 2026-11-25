#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "C2DASource.h"  // verified class header (tools/adopt.py)
// CRules.h embeds a partial table interface; retain the complete interface above.
// Supplement the store's missing nonvirtual declaration; its layout is unchanged.
#define LoadEnvironmentTables() LoadEnvironmentTables(); void* FindTableByName(void* name)
#include "CRules.h"  // verified class header (tools/adopt.py)
#undef LoadEnvironmentTables


extern CRules* g_rules;



// FUNCTION: 0x006543B0
int ScriptCommand::GETM2DAROWIDFROMROWINDEX(int, int argc)
{
    int tableIdx = -1;
    if (g_pVirtualMachine->StackPopInteger(&tableIdx) == 0)
        return -639;
    int rowIdx = 0;
    if (g_pVirtualMachine->StackPopInteger(&rowIdx) == 0)
        return -639;
    ECBase::ECString name;
    if (argc > 2) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
    }
    C2DASource* table;
    if (tableIdx != -1) {
        GdaStore* s = g_rules->gdaStore;
        table = (C2DASource*)s->FindTable(tableIdx);
    } else {
        GdaStore* s = g_rules->gdaStore;
        table = (C2DASource*)s->FindTableByName(&name);
    }
    int outRow = -1;
    if (table != 0)
        table->GetIntByRowIndex(rowIdx, 0x66fbc936, &outRow);
    if (g_pVirtualMachine->StackPushInteger(outRow) == 0)
        return -638;
    return 0;
}
