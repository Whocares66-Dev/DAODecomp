#include "ECBase/ECString.h"
#include <windows.h>
#include "C2DASource.h"  // verified class header (tools/adopt.py)

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
    void* FindTableByName(void* name);
};

class CRulesData {
public:
    int unk0;
    GdaStore* gdaStore;
};

class CRules {
public:
    CRulesData CRules_data;
};

extern CRules* g_rules;
extern wchar_t DAT_00adee0c;

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(ECBase::ECString* out);
    int StackPushResource(ECBase::ECString* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETM2DARESOURCE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00654150
int ScriptCommand::GETM2DARESOURCE(int, int argc)
{
    ECBase::ECString column;
    ECBase::ECString result;
    int tableId = -1;
    ECBase::ECString name;
    int row;
    if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&column) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return -639;
    if (argc > 3) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
    }
    C2DASource* table;
    if (tableId != -1)
        table = g_rules->CRules_data.gdaStore->FindTable(tableId);
    else
        { CRules* rules = g_rules; GdaStore* store = rules->CRules_data.gdaStore; table = (C2DASource*)store->FindTableByName(&name); }
    if (table != 0) {
        unsigned int hash = ((ECBase::ECString*)&column)->Trim(&DAT_00adee0c).ToLowerAscii().Crc32();
        table->GetStringByRowId(row, hash, &result);
    }
    if (g_pVirtualMachine->StackPushResource(&result) == 0)
        return -638;
    return 0;
}
