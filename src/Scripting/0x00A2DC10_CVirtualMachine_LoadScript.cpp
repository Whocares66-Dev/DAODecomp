#include "CVirtualMachine.h"
#include "CVirtualMachineScript.h"
#include "Resources.h"

extern unsigned int DAT_00AF046C;

static __forceinline const wchar_t* StringData(const ECBase::ECString& s)
{
 return s.c_str();
}
__forceinline Resources::~Resources() { Release(); }


// FUNCTION: 0x00A2DC10
int CVirtualMachine::LoadScript(ECBase::ECString* scriptName)
{
 ++nestingLevel;
 if (nestingLevel >= 10) {
  int i = nestingLevel - 1;
  ECBase::ECString msg;
  ECBase::ECString::Format(&msg, L"%s", StringData(*scriptName));
  for (; i >= 0; --i)
   ECBase::ECString::Format(&msg, L"%s <- %s", StringData(msg), StringData(scripts[i].name));
  --nestingLevel;
  return -633;
 }
 ECBase::ECString fullName;
 ECBase::ECString::Format(&fullName, L"%ls%ls", StringData(*scriptName), StringData(compiledExtension));
 Resources res = Resources::Find(&fullName, DAT_00AF046C);
 if (!res.resource) { --nestingLevel; return -634; }
 scripts[nestingLevel].name = *scriptName;
 if (!scripts[nestingLevel].ParseHeader(&res)) { --nestingLevel; return -635; }
 return 0;
}


