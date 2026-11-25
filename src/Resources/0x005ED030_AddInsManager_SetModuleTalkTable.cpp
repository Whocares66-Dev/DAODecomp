#include "CTlkTable.h"
#include "ECBase/ECString.h"

class PathString : public ECBase::ECString {
public:
    __forceinline PathString(const char* value, int) : ECBase::ECString(value) {}
};

class ReplacementText : public ECBase::ECString {
public:
    ReplacementText(const char* value) : ECBase::ECString(value) {}
};
extern CTlkTable* g_tlkTable;
// FUNCTION: 0x005ED030
bool __stdcall AddInsManager::SetModuleTalkTable(const ECBase::ECString* name,int priority,bool mount)
{
 bool result = false;
 ECBase::ECString lower = name->ToLowerAscii();
 lower.ReplaceAll((ECBase::ECString*)&ReplacementText(" "), (ECBase::ECString*)&ReplacementText(""));
 if (mount) {
  bool ok = ECResMan::Manager()->AddSource(&(ECBase::ECString(L"ADDINS:") + name->ToLowerAscii() + L"\\" + PathString("module", 0) + L"\\" + PathString("data", 0) + L"\\" + PathString("talktables", 0) + L"\\"), true, priority + 9000, 0, 0, 0, 0) == 1;
  if (!ok) ok = ECResMan::Manager()->AddSource(&(ECBase::ECString(L"BUILD_ADDINS:") + name->ToLowerAscii() + L"\\" + PathString("module", 0) + L"\\" + PathString("data", 0) + L"\\" + PathString("talktables", 0) + L"\\"), true, priority + 19000, 0, 0, 0, 0) == 1;
  if (ok) result = true;
  if (g_tlkTable->LoadTables(lower)) result |= true;
 } else {
  bool ok = ECResMan::Manager()->ReleaseSource(&(ECBase::ECString(L"ADDINS:") + name->ToLowerAscii() + L"\\" + PathString("module", 0) + L"\\" + PathString("data", 0) + L"\\" + PathString("talktables", 0) + L"\\")) == 1;
  if (!ok) ok = ECResMan::Manager()->ReleaseSource(&(ECBase::ECString(L"BUILD_ADDINS:") + name->ToLowerAscii() + L"\\" + PathString("module", 0) + L"\\" + PathString("data", 0) + L"\\" + PathString("talktables", 0) + L"\\")) == 1;
  if (ok) result = true;
  if (g_tlkTable->UnloadFile(lower)) result |= true;
 }
 return result;
}
