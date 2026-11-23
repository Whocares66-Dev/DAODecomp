#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// The named lookup is defined alongside GdaStore::FindTable in Resources.
#define LoadEnvironmentTables() LoadEnvironmentTables(); C2DASource* FindTableByName(ECBase::ECString* name)
#include "CRules.h"  // verified class header (tools/adopt.py)
#undef LoadEnvironmentTables
extern wchar_t DAT_00adee0c[];
class ScriptString {
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
    void FUN_004C0D90();
    void FUN_004C0DB0();
public:
    __forceinline ScriptString() { FUN_004C0D90(); }
    __forceinline ~ScriptString() { FUN_004C0DB0(); }
    __forceinline ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(this); }
};
typedef ScriptString (ECBase::ECString::*TrimMethod)(void*);
class String { public: ScriptString ToLowerAscii(); };

extern CRules* g_rules;
class CVirtualMachine { public: int StackPopInteger(int*); int StackPopString(ECBase::ECString*); int StackPushString(ECBase::ECString*); int StackPushResource(ECBase::ECString*); int StackPushInteger(int); int StackPushFloat(float); };
extern CVirtualMachine* g_VirtualMachine;
class ClientScriptCommand { public: int GETM2DASTRING(int, int); };
// FUNCTION: 0x006D6AF0
int ClientScriptCommand::GETM2DASTRING(int commandId, int argumentCount) {
 int tableId = -1;
 ScriptString name;
 ScriptString value;
 ScriptString resource;
 float fval = 0.0f;
 int row = 0;
 int ival = 0;
 ScriptString tableName;
 if (!g_VirtualMachine->StackPopInteger(&tableId)) return -639;
 if (!g_VirtualMachine->StackPopString(&name.value())) return -639;
 if (!g_VirtualMachine->StackPopInteger(&row)) return -639;
 if (argumentCount > 3 && !g_VirtualMachine->StackPopString(&tableName.value())) return -639;
 C2DASource* src = 0;
 if (g_rules) { if (tableId != -1) { GdaStore* store = g_rules->gdaStore; src = store->FindTable(tableId); } else { GdaStore* store = g_rules->gdaStore; src = store->FindTableByName(&tableName.value()); } }
 switch(commandId) {
 case 99:
  if (src) src->GetStringByRowId(row, ((String&)(name.value().*reinterpret_cast<TrimMethod>(&ECBase::ECString::Trim))(DAT_00adee0c)).ToLowerAscii().value().Crc32(), &value);
  if (!g_VirtualMachine->StackPushString(&value.value())) return -638;
  break;
 case 100:
  if (src) { unsigned crc = ((String&)(name.value().*reinterpret_cast<TrimMethod>(&ECBase::ECString::Trim))(DAT_00adee0c)).ToLowerAscii().value().Crc32(); src->GetStringByRowId(row, crc, &resource); }
  if (!g_VirtualMachine->StackPushResource(&resource.value())) return -638;
  break;
 case 101:
  if (src) src->GetIntByRowId(row, ((String&)(name.value().*reinterpret_cast<TrimMethod>(&ECBase::ECString::Trim))(DAT_00adee0c)).ToLowerAscii().value().Crc32(), &ival);
  if (!g_VirtualMachine->StackPushInteger(ival)) return -638;
  break;
 case 102:
  if (src) src->GetFloatByRowId(row, ((String&)(name.value().*reinterpret_cast<TrimMethod>(&ECBase::ECString::Trim))(DAT_00adee0c)).ToLowerAscii().value().Crc32(), &fval);
  if (!g_VirtualMachine->StackPushFloat(fval)) return -638;
  break;
 }
 return 0;
}
