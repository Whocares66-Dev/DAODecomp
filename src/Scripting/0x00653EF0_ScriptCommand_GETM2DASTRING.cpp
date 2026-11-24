#include <windows.h>
#include "C2DASource.h"  // verified class header (tools/adopt.py)

#include "ECBase/ECString.h"
#include "CRules.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(ECBase::ECString* out);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;
extern wchar_t DAT_00adee0c[];

extern CRules* g_rules;

class ScriptCommand {
public:
    int GETM2DASTRING(int, int argc);
    int unk0;
    int mode;
};

// FUNCTION: 0x00653EF0
int ScriptCommand::GETM2DASTRING(int, int argc)
{
    ECBase::ECString columnName;
    ECBase::ECString result;
    int handle = -1;
    ECBase::ECString tableName;
    int row;
    if (g_pVirtualMachine->StackPopInteger(&handle) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&columnName) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return -639;
    if (argc > 3) {
        if (g_pVirtualMachine->StackPopString(&tableName) == 0)
            return -639;
    }
    if (g_rules != 0) {
        C2DASource* table;
        if (handle != -1) {
            GdaStore* store = g_rules->gdaStore;
            table = store->FindTable(handle);
        } else {
            GdaStore* store = g_rules->gdaStore;
            table = store->FindTableByName(&tableName);
        }
        if (table != 0) {
            table->GetStringByRowId(row, columnName.Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &result);
        }
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return -638;
    return 0;
}
