namespace std {
class wstring {
public:
 int unused; wchar_t buffer[8]; int length; unsigned capacity;
 wstring(); ~wstring(); wstring& operator=(const wstring&);
 const wchar_t* c_str() const { return capacity >= 8 ? *(const wchar_t* const*)buffer : buffer; }
};
}
namespace ECBase { namespace ECString { void __cdecl Format(void*, const wchar_t*, ...); } }
class Resource;
class Resources {
public:
 Resource* resource;
 void Release();
 __forceinline ~Resources() { Release(); }
 static Resources Find(void*, unsigned int);
};
extern unsigned int DAT_00AF046C;
class CVirtualMachineScript {
public:
 char pad0[0x220]; std::wstring name; char pad1[4];
 bool ParseHeader(void*);
};
class CVirtualMachine {
public:
 char pad0[4]; std::wstring compiledExtension; char pad1[0x44]; int nestingLevel; CVirtualMachineScript scripts[10];
 int LoadScript(std::wstring*);
};
// FUNCTION: 0x00A2DC10
int CVirtualMachine::LoadScript(std::wstring* scriptName)
{
 ++nestingLevel;
 if (nestingLevel >= 10) {
  int i = nestingLevel - 1;
  std::wstring msg;
  ECBase::ECString::Format(&msg, L"%s", scriptName->c_str());
  for (; i >= 0; --i)
   ECBase::ECString::Format(&msg, L"%s <- %s", msg.c_str(), scripts[i].name.c_str());
  --nestingLevel;
  return -633;
 }
 std::wstring fullName;
 ECBase::ECString::Format(&fullName, L"%ls%ls", scriptName->c_str(), compiledExtension.c_str());
 Resources res = Resources::Find(&fullName, DAT_00AF046C);
 if (!res.resource) { --nestingLevel; return -634; }
 scripts[nestingLevel].name = *scriptName;
 if (!scripts[nestingLevel].ParseHeader(&res)) { --nestingLevel; return -635; }
 return 0;
}


