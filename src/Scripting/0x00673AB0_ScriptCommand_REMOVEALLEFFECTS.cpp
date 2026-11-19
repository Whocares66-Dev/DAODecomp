#include <windows.h>

namespace std {
template<class T>
class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

namespace EffectMatcher {
    int IgnoreDeathIs(void);
    int AbilityIsInjury(void);
}

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
    void PushBackMatcher(void* testFunction, int value, bool flag);
    void PushBack(void* entry);
};

class EffectsHolder {
public:
    void RemoveMatchingEffects(EffectMatcherVector* matcherVector, bool includeProtected);
};

class GameObject {
public:
    virtual void* vf00();
    virtual void* vf04();
    virtual void* vf08();
    virtual void* vf0C();
    virtual void* vf10();
    virtual void* vf14();
    virtual void* vf18();
    virtual void* vf1C();
    virtual void* vf20();
    virtual void* vf24();
    virtual void* vf28();
    virtual void* vf2C();
    virtual void* vf30();
    virtual void* vf34();
    virtual void* vf38();
    virtual EffectsHolder* GetEffectsHolder();
};

class ScriptCommand {
public:
    int REMOVEALLEFFECTS(int, int);
    int SETABILITYRESULT(int, int);
    int unk0;
    int mode;
};

struct MatcherEntry {
    void* fn;
    int value;
    bool flag;
};

// FUNCTION: 0x00673AB0
int ScriptCommand::REMOVEALLEFFECTS(int, int)
{
    MatcherEntry e;
    int ignoreDeath;
    int injury;
    unsigned int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    injury = 1;
    if (g_pVirtualMachine->StackPopInteger(&injury) == 0)
        return -639;
    ignoreDeath = 0;
    if (g_pVirtualMachine->StackPopInteger(&ignoreDeath) == 0)
        return -639;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        EffectsHolder* holder = obj->GetEffectsHolder();
        if (holder != 0) {
            EffectMatcherVector matchers(0);
            if (ignoreDeath != 0)
                matchers.PushBackMatcher(EffectMatcher::IgnoreDeathIs, 0, false);
            if (injury != 0) {
                MatcherEntry e;
                e.fn = EffectMatcher::AbilityIsInjury;
                e.value = 0;
                e.flag = true;
                matchers.PushBack(&e);
            }
            holder->RemoveMatchingEffects(&matchers, false);
        }
    }
    return 0;
}
