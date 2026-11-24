#include <windows.h>
#include "C2DASource.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "CRules.h"

class CVirtualMachine { public: int StackPopInteger(int*); int StackPopString(ECBase::ECString*); int StackPushFloat(float); };
extern CVirtualMachine* g_pVirtualMachine;
extern CRules* g_rules;
extern const wchar_t DAT_00ADEE0C[];
class ScriptCommand { public: int GETM2DAFLOAT(int, int); };
// FUNCTION: 0x006547C0
int ScriptCommand::GETM2DAFLOAT(int, int argc) {
 int tableId = -1;
 ECBase::ECString colName;
 float value = 0.0f;
 int rowId = 0;
 ECBase::ECString tableName;
 if (!g_pVirtualMachine->StackPopInteger(&tableId)) return -639;
 if (!g_pVirtualMachine->StackPopString(&colName)) return -639;
 if (!g_pVirtualMachine->StackPopInteger(&rowId)) return -639;
 if (argc > 3 && !g_pVirtualMachine->StackPopString(&tableName)) return -639;
 C2DASource* table;
 if (tableId != -1) table = g_rules->gdaStore->FindTable(tableId);
 else { GdaStore* store = g_rules->gdaStore; table = store->FindTableByName(&tableName); }
 if (table) table->GetFloatByRowId(rowId, colName.Trim(DAT_00ADEE0C).ToLowerAscii().Crc32(), &value);
 if (!g_pVirtualMachine->StackPushFloat(value)) return -638;
 return 0;
}


