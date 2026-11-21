#include <windows.h>
#include "CRules.h"  // verified class header (tools/adopt.py)
namespace ECBase { class ECString; }
class String;
namespace std { class wstring { public: char pad[28]; wstring(); ~wstring(); }; }
namespace ECBase { class ECString : public std::wstring { public: String Trim(wchar_t* chars); unsigned int Crc32(); }; }
class String : public ECBase::ECString { public: ECBase::ECString ToLowerAscii(); };



class CVirtualMachine { public: int StackPopInteger(int* out); int StackPopString(std::wstring* out); int StackPushResource(std::wstring* in); };
extern CVirtualMachine* g_VirtualMachine;
extern CRules* g_rules;
extern wchar_t DAT_00adee0c[];
class ClientScriptCommand { public: int GET2DARESOURCE(int commandId, int argumentCount); };
// FUNCTION: 0x006D5120
int ClientScriptCommand::GET2DARESOURCE(int commandId, int argumentCount)
{
 std::wstring name;
 std::wstring result;
 int tableId = -1;
 int rowId;
 if (!g_VirtualMachine->StackPopInteger(&tableId)) return -0x27f;
 if (!g_VirtualMachine->StackPopString(&name)) return -0x27f;
 if (!g_VirtualMachine->StackPopInteger(&rowId)) return -0x27f;
 GdaStore* store = g_rules->gdaStore;
 C2DASource* table = store->FindTable(tableId);
 if (table) {
  unsigned int crc = ((ECBase::ECString*)&name)->Trim(DAT_00adee0c).ToLowerAscii().Crc32();
  table->GetStringByRowId(rowId, crc, &result);
 }
 if (!g_VirtualMachine->StackPushResource(&result)) return -0x27e;
 return 0;
}

