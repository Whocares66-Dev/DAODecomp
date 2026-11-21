#include <windows.h>
#include "CRules.h"  // verified class header (tools/adopt.py)







class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CRules* g_rules;

class ScriptCommand {
public:
    int GETHASHEDM2DAINT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00654700
int ScriptCommand::GETHASHEDM2DAINT(int, int)
{
    int tableId;
    unsigned int row;
    int rowId;
    int value;
    tableId = -1;
    row = 0;
    rowId = 0;
    value = 0;
    if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int*)&row) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&rowId) == 0)
        return -639;
    if (tableId != -1) {
        GdaStore* store = g_rules->gdaStore;
        C2DASource* t = store->FindTable(tableId);
        if (t != 0)
            t->GetIntByRowId(rowId, row, &value);
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}
