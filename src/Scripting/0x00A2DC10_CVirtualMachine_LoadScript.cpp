// Isolate the script header's abbreviated dependency declarations.
#define wstring ScriptHeaderWString
#define Resources ScriptHeaderResources
#include "CVirtualMachineScript.h"
#undef Resources
#undef wstring
#define ECString ResourceHeaderECString
#include "Resources.h"
#undef ECString

namespace ECBase { namespace ECString { void __cdecl Format(void*, const wchar_t*, ...); } }
extern unsigned int DAT_00AF046C;

static __forceinline const wchar_t* StringData(const std::wstring& s)
{
 return s.capacity >= 8 ? *(const wchar_t* const*)s.buffer : s.buffer;
}
__forceinline Resources::~Resources() { Release(); }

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
  ECBase::ECString::Format(&msg, L"%s", StringData(*scriptName));
  for (; i >= 0; --i)
   ECBase::ECString::Format(&msg, L"%s <- %s", StringData(msg), StringData((const std::wstring&)scripts[i].name));
  --nestingLevel;
  return -633;
 }
 std::wstring fullName;
 ECBase::ECString::Format(&fullName, L"%ls%ls", StringData(*scriptName), StringData(compiledExtension));
 Resources res = Resources::Find(&fullName, DAT_00AF046C);
 if (!res.resource) { --nestingLevel; return -634; }
 (std::wstring&)scripts[nestingLevel].name = *scriptName;
 if (!scripts[nestingLevel].ParseHeader(&res)) { --nestingLevel; return -635; }
 return 0;
}


