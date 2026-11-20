#include <windows.h>

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace EffectMatcher {
    typedef void (*Fn)();
    void TypeIs();
    void IdIs();
}

struct EffectMatcherEntry { void* fn; int id; unsigned char flag; };

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(EffectMatcher::Fn, int, bool);
    void PushBack(EffectMatcherEntry* e);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};
extern CVirtualMachine* g_pVirtualMachine;

class EffectsHolder {
public:
    void RemoveMatchingEffects(void* matchers, bool includeProtected);
};
class Item {
public:
    char pad0[0x70];
    EffectsHolder effects;
    char pad1[0x75 - 0x70 - sizeof(EffectsHolder)];
    unsigned char busy;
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
        EffectMatcherEntry entry;
        EffectMatcherVector filter((EffectMatcher::Fn)EffectMatcher::TypeIs, 4, false);
        entry.fn = (void*)EffectMatcher::IdIs;
        entry.id = id;
        entry.flag = 0;
        filter.PushBack(&entry);
        item->busy = 1;
        item->effects.RemoveMatchingEffects(&filter, false);
        item->busy = 0;
    }
    return 0;
}
