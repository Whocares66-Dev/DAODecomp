#include "EffectMatcherVector.h"
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)

// Predicate absent from the consolidated header.
namespace EffectPredicates {
class EffectMatcher { public: static bool __stdcall IdIs(CGameEffect*, int); };
}

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};
extern CVirtualMachine* g_pVirtualMachine;

class Item {
public:
    char pad0[0x70];
    EffectsHolder effects;
};
class CClientExoApp {
public:
    Item* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;
class ScriptCommand { public: int REMOVEITEMVFX(int, int); };

// FUNCTION: 0x006747F0
int ScriptCommand::REMOVEITEMVFX(int, int)
{
    int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0) return -639;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0) return -639;
    Item* item = g_clientExoApp->GetItemById(obj);
    if (item != 0) {
        EffectMatchRule entry;
        EffectMatcherVector filter((EffectMatcher::Fn)EffectMatcher::TypeIs, 4, false);
        entry.fn = (void*)EffectPredicates::EffectMatcher::IdIs;
        entry.value = id;
        entry.flag = false;
        filter.PushBack(&entry);
        item->effects.immediate = true;
        item->effects.RemoveMatchingEffects(&filter, false);
        item->effects.immediate = false;
    }
    return 0;
}
