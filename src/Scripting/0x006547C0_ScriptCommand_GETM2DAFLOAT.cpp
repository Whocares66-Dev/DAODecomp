#include <windows.h>
namespace std { class wstring { public: char pad[28]; wstring(); ~wstring(); }; }
class String : public std::wstring { public: String ToLowerAscii(); };
namespace ECBase { class ECString : public String { public: String Trim(const wchar_t*); unsigned Crc32(); }; }
class C2DASource { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void GetFloatByRowId(int, unsigned, float*); };
class GdaStore { public: C2DASource* FindTable(unsigned); C2DASource* FindTableByName(void*); };
class CRules { public: int unk0; GdaStore* gdaStore; };
class CVirtualMachine { public: int StackPopInteger(int*); int StackPopString(std::wstring*); int StackPushFloat(float); };
extern CVirtualMachine* g_pVirtualMachine;
extern CRules* g_rules;
extern const wchar_t DAT_00ADEE0C[];
class ScriptCommand { public: int GETM2DAFLOAT(int, int); };
// FUNCTION: 0x006547C0
int ScriptCommand::GETM2DAFLOAT(int, int argc) {
 int tableId = -1;
 std::wstring colName;
 float value = 0.0f;
 int rowId = 0;
 std::wstring tableName;
 if (!g_pVirtualMachine->StackPopInteger(&tableId)) return -639;
 if (!g_pVirtualMachine->StackPopString(&colName)) return -639;
 if (!g_pVirtualMachine->StackPopInteger(&rowId)) return -639;
 if (argc > 3 && !g_pVirtualMachine->StackPopString(&tableName)) return -639;
 C2DASource* table;
 if (tableId != -1) table = g_rules->gdaStore->FindTable(tableId);
 else { GdaStore* store = g_rules->gdaStore; table = store->FindTableByName(&tableName); }
 if (table) table->GetFloatByRowId(rowId, ((ECBase::ECString&)((ECBase::ECString&)colName).Trim(DAT_00ADEE0C).ToLowerAscii()).Crc32(), &value);
 if (!g_pVirtualMachine->StackPushFloat(value)) return -638;
 return 0;
}


