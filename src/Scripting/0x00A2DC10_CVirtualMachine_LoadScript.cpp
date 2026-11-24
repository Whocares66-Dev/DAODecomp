// Isolate the script header's abbreviated dependency declarations.
#define Resources ScriptHeaderResources
#include "CVirtualMachineScript.h"
#undef Resources
#include "Resources.h"

namespace ECBase { namespace ECString { void __cdecl Format(void*, const wchar_t*, ...); } }
extern unsigned int DAT_00AF046C;

static __forceinline const wchar_t* StringData(const ECBase::ECString& s)
{
 return s.capacity >= 8 ? *(const wchar_t* const*)s.buffer : s.buffer;
}
__forceinline Resources::~Resources() { Release(); }

class CVirtualMachine {
public:
 char pad0[4]; ECBase::ECString compiledExtension; char pad1[0x44]; int nestingLevel; CVirtualMachineScript scripts[10];
 int LoadScript(ECBase::ECString*);
};
// FUNCTION: 0x00A2DC10
int CVirtualMachine::LoadScript(ECBase::ECString* scriptName)
{
 ++nestingLevel;
 if (nestingLevel >= 10) {
  int i = nestingLevel - 1;
  ECBase::ECString msg;
  ECBase::ECString::Format(&msg, L"%s", StringData(*scriptName));
  for (; i >= 0; --i)
   ECBase::ECString::Format(&msg, L"%s <- %s", StringData(msg), StringData((const ECBase::ECString&)scripts[i].name));
  --nestingLevel;
  return -633;
 }
 ECBase::ECString fullName;
 ECBase::ECString::Format(&fullName, L"%ls%ls", StringData(*scriptName), StringData(compiledExtension));
 Resources res = Resources::Find(&fullName, DAT_00AF046C);
 if (!res.resource) { --nestingLevel; return -634; }
 (ECBase::ECString&)scripts[nestingLevel].name = *scriptName;
 if (!scripts[nestingLevel].ParseHeader(&res)) { --nestingLevel; return -635; }
 return 0;
}


