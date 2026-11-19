#include <windows.h>

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class EffectMatcher {
public:
    static int TypeIs(int);
    static int AbilityIs(int);
    static int CreatorIs(int);
};

struct EffectMatcherEntry {
    void* fn;
    int value;
    bool flag;
};

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
    ~EffectMatcherVector() { _Tidy(); }
    void PushBack(EffectMatcherEntry* entry);
};

class EffectsHolder {
public:
    void RemoveMatchingEffects(EffectMatcherVector* matchers, bool includeProtected);
};

class GameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual EffectsHolder* GetEffectsHolder();
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REMOVEEFFECTSBYPARAMETERS(int, int);
};

// FUNCTION: 0x00673940
int ScriptCommand::REMOVEEFFECTSBYPARAMETERS(int, int)
{
    int objectId;
    int typeValue;
    int abilityValue;
    int creatorValue;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&typeValue) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&abilityValue) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&creatorValue) == 0)
        return -639;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objectId);
    if (obj == 0)
        return 0;
    EffectsHolder* holder = obj->GetEffectsHolder();
    if (holder == 0)
        return 0;
    EffectMatcherVector matchers(0);
    if (typeValue != 0) {
        EffectMatcherEntry e;
        e.fn = (void*)&EffectMatcher::TypeIs;
        e.value = typeValue;
        e.flag = false;
        matchers.PushBack(&e);
    }
    if (abilityValue > 0) {
        EffectMatcherEntry e;
        e.fn = (void*)&EffectMatcher::AbilityIs;
        e.value = abilityValue;
        e.flag = false;
        matchers.PushBack(&e);
    }
    if (creatorValue != -1) {
        EffectMatcherEntry e;
        e.fn = (void*)&EffectMatcher::CreatorIs;
        e.value = creatorValue;
        e.flag = false;
        matchers.PushBack(&e);
    }
    holder->RemoveMatchingEffects(&matchers, false);
    return 0;
}
