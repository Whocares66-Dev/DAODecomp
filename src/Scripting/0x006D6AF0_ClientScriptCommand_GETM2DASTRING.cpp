#include <windows.h>
#include "C2DASource.h"
namespace std { class wstring { public: wchar_t pad[14]; wstring(); ~wstring(); }; }
extern wchar_t DAT_00adee0c[];
namespace ECBase { class ECString; }
class String : public std::wstring { public: ECBase::ECString ToLowerAscii(); };
namespace ECBase { class ECString : public String { public: String Trim(const wchar_t*); unsigned int Crc32(); }; }
class GdaStore { public: C2DASource* FindTable(unsigned int); C2DASource* FindTableByName(std::wstring*); };
class CRules { public: int unk0; GdaStore* gdaStore; };
extern CRules* g_rules;
class CVirtualMachine { public: int StackPopInteger(int*); int StackPopString(std::wstring*); int StackPushString(std::wstring*); int StackPushResource(std::wstring*); int StackPushInteger(int); int StackPushFloat(float); };
extern CVirtualMachine* g_VirtualMachine;
class ClientScriptCommand { public: int GETM2DASTRING(int, int); };
// FUNCTION: 0x006D6AF0
int ClientScriptCommand::GETM2DASTRING(int commandId, int argumentCount) {
 int tableId = -1;
 std::wstring name;
 std::wstring value;
 std::wstring resource;
 float fval = 0.0f;
 int row = 0;
 int ival = 0;
 std::wstring tableName;
 if (!g_VirtualMachine->StackPopInteger(&tableId)) return -639;
 if (!g_VirtualMachine->StackPopString(&name)) return -639;
 if (!g_VirtualMachine->StackPopInteger(&row)) return -639;
 if (argumentCount > 3 && !g_VirtualMachine->StackPopString(&tableName)) return -639;
 C2DASource* src = 0;
 if (g_rules) { if (tableId != -1) { GdaStore* store = g_rules->gdaStore; src = store->FindTable(tableId); } else { GdaStore* store = g_rules->gdaStore; src = store->FindTableByName(&tableName); } }
 switch(commandId) {
 case 99:
  if (src) src->GetStringByRowId(row, ((ECBase::ECString*)&name)->Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &value);
  if (!g_VirtualMachine->StackPushString(&value)) return -638;
  break;
 case 100:
  if (src) { unsigned crc = ((ECBase::ECString*)&name)->Trim(DAT_00adee0c).ToLowerAscii().Crc32(); src->GetStringByRowId(row, crc, &resource); }
  if (!g_VirtualMachine->StackPushResource(&resource)) return -638;
  break;
 case 101:
  if (src) src->GetIntByRowId(row, ((ECBase::ECString*)&name)->Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &ival);
  if (!g_VirtualMachine->StackPushInteger(ival)) return -638;
  break;
 case 102:
  if (src) src->GetFloatByRowId(row, ((ECBase::ECString*)&name)->Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &fval);
  if (!g_VirtualMachine->StackPushFloat(fval)) return -638;
  break;
 }
 return 0;
}
