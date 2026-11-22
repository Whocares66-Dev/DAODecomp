namespace std {
class wstring {
public:
 int unk0; wchar_t buf[8]; unsigned size, capacity;
 wstring(const char*); __forceinline wstring(const char* s, int) { this->wstring::wstring(s); }
 wstring(const wchar_t*);
 ~wstring();
 wstring operator+(const wstring&) const;
 wstring operator+(const wchar_t*) const;
};
}
namespace ECBase { class ECString : public std::wstring { public: ECString(const char* s):std::wstring(s) {} void ReplaceAll(ECString*, ECString*); }; }
class String { public: ECBase::ECString ToLowerAscii() const; };
namespace ECResMan { class ResMan { public: char AddSource(const std::wstring*,bool,int,int,int,int,int); char ReleaseSource(const std::wstring*); }; ResMan* __cdecl Manager(); }
class CTlkTable { public: bool LoadTables(const std::wstring&); bool UnloadFile(const ECBase::ECString&); };
extern CTlkTable* g_tlkTable;
class AddInsManager { public: static bool __stdcall SetModuleTalkTable(const String*,int,bool); };
// FUNCTION: 0x005ED030
bool __stdcall AddInsManager::SetModuleTalkTable(const String* name,int priority,bool mount)
{
 bool result = false;
 ECBase::ECString lower = name->ToLowerAscii();
 lower.ReplaceAll(&ECBase::ECString(" "), &ECBase::ECString(""));
 if (mount) {
  bool ok = ECResMan::Manager()->AddSource(&(std::wstring(L"ADDINS:") + name->ToLowerAscii() + L"\\" + std::wstring("module", 0) + L"\\" + std::wstring("data", 0) + L"\\" + std::wstring("talktables", 0) + L"\\"), true, priority + 9000, 0, 0, 0, 0) == 1;
  if (!ok) ok = ECResMan::Manager()->AddSource(&(std::wstring(L"BUILD_ADDINS:") + name->ToLowerAscii() + L"\\" + std::wstring("module", 0) + L"\\" + std::wstring("data", 0) + L"\\" + std::wstring("talktables", 0) + L"\\"), true, priority + 19000, 0, 0, 0, 0) == 1;
  if (ok) result = true;
  if (g_tlkTable->LoadTables(lower)) result |= true;
 } else {
  bool ok = ECResMan::Manager()->ReleaseSource(&(std::wstring(L"ADDINS:") + name->ToLowerAscii() + L"\\" + std::wstring("module", 0) + L"\\" + std::wstring("data", 0) + L"\\" + std::wstring("talktables", 0) + L"\\")) == 1;
  if (!ok) ok = ECResMan::Manager()->ReleaseSource(&(std::wstring(L"BUILD_ADDINS:") + name->ToLowerAscii() + L"\\" + std::wstring("module", 0) + L"\\" + std::wstring("data", 0) + L"\\" + std::wstring("talktables", 0) + L"\\")) == 1;
  if (ok) result = true;
  if (g_tlkTable->UnloadFile(lower)) result |= true;
 }
 return result;
}




