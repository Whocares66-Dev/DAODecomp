#include "EffectMatcherVector.h"
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
class CClientItem { public: char pad[0x70]; EffectsHolder effects; };
class CClientExoApp { public: void* GetItemById(unsigned int); };
extern CClientExoApp* g_clientExoApp;
class CVirtualMachine { public: int StackPopObject(unsigned int*); };
extern CVirtualMachine* g_pVirtualMachine;
class ScriptCommand { public: int REMOVEALLITEMVFXS(int,int); };
// FUNCTION: 0x006748E0
int ScriptCommand::REMOVEALLITEMVFXS(int, int) {
 unsigned int id;
 if (!g_pVirtualMachine->StackPopObject(&id)) return -639;
 CClientItem* item = (CClientItem*)g_clientExoApp->GetItemById(id);
 if (item) {
  item->effects.immediate = true;
  item->effects.RemoveMatchingEffects(&EffectMatcherVector((EffectMatcher::Fn)&EffectMatcher::TypeIs, 4, false), false);
  item->effects.immediate = false;
 }
 return 0;
}
