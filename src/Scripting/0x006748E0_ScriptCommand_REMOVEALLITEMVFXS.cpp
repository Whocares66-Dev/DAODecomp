#include <windows.h>
namespace std { template<class T> class vector { public: int pad[4]; void _Tidy() throw(); ~vector() { _Tidy(); } }; }
class EffectMatcher { public: static int TypeIs(); };
class EffectMatcherVector : public std::vector<void*> { public: EffectMatcherVector(int (*)(void), int, bool); };
class EffectsHolder { public: void RemoveMatchingEffects(const EffectMatcherVector*, bool); };
class CClientItem { public: char pad[0x70]; EffectsHolder effects; char pad71[4]; bool unk75; };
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
  item->unk75 = true;
  item->effects.RemoveMatchingEffects(&EffectMatcherVector(&EffectMatcher::TypeIs, 4, false), false);
  item->unk75 = false;
 }
 return 0;
}
