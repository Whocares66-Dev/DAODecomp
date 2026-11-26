#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"
#include "CClientExoApp.h"
#include "SmartData/Attribute.h"
#include "EffectMatcherVector.h"
#include "EffectsHolder.h"

class CCItem {
public:
    void CollectProperties(ECBase::ECDynArray<int>* out, bool flag);
};

class CCCreatureStats {
public:
    void ForScript_GetConditionedAbilities(ECBase::ECDynArray<int>* out, int conditions);
};







class CCCreature {
public:
    int pad0[0x7c4 / 4];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};
extern CClientExoApp* g_clientExoApp;

class EngineStruct {
public:
    virtual ~EngineStruct();
    int pad4[7];
    int unk20;
    int pad24;
    int kind;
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



namespace EffectPredicates {
class EffectMatcher {
public:
    static bool __stdcall IdIs(void* effect, int id);
};
}

// From src/Scripting/0x00674260_ScriptCommand_GETITEMPROPERTIES.cpp
// FUNCTION: 0x00674260
int ScriptCommand::GETITEMPROPERTIES(int, int)
{
    int flag = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    ECBase::ECDynArray<int> v;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        item->CollectProperties(&v, flag != 0);
    ScriptArray* p = new ScriptArray(&v);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    delete p;
    return 0;
}

// From src/Scripting/0x006743A0_ScriptCommand_GETCONDITIONEDABILITIES.cpp
// FUNCTION: 0x006743A0
int ScriptCommand::GETCONDITIONEDABILITIES(int, int)
{
    int creatureId;
    int conditions;
    ScriptArray* p;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&conditions) == 0)
        return -639;
    CCCreature* creature = (CCCreature*)g_clientExoApp->GetCreatureById(creatureId);
    ECBase::ECDynArray<int> abilities;
    if (creature != 0) {
        CCCreatureStats* b = creature->attr.Get();
        b->ForScript_GetConditionedAbilities(&abilities, conditions);
    }
    p = new ScriptArray(&abilities);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    delete p;
    return 0;
}

// From src/Scripting/0x00674590_ScriptCommand_REMOVEEFFECT.cpp
// FUNCTION: 0x00674590
int ScriptCommand::REMOVEEFFECT(int, int)
{
    int objId;
    EngineStruct* obj = 0;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&obj) == 0)
        return -639;
    GameObject* go = (GameObject*)g_clientExoApp->GetGameObjectById(objId);
    EffectsHolder* h = go->GetEffectsHolder();
    if (h != 0)
    {
        if (obj != 0)
        {
            if (obj->kind != 6 && obj->kind != 5)
            {
                h->RemoveMatchingEffects(&EffectMatcherVector((EffectMatcher::Fn)&EffectPredicates::EffectMatcher::IdIs, obj->unk20, false), false);
            }
        }
    }
    if (obj != 0)
    {
        delete obj;
    }
    return 0;
}
