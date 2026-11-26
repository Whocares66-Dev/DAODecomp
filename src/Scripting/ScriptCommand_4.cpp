#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCParty.h"
#include "ECBase/ECString.h"
#include "CResRef.h"
#include <windows.h>
#include <CCItem.h>
#include <ItemPossessor.h>
#include "ItemMove.h"
#include "EffectMatcherVector.h"
#include "EffectsHolder.h"
#include "EffectsHolder.h" // verified class header (tools/adopt.py)
#include "CCObject.h"
#include "CCArea.h"
#include "CCPlayer.h"

template <> CCItem*& ECBase::ECDynArray<CCItem*>::Back();

extern unsigned int g_inventoryFlags;

extern int DAT_00B5940C;

struct InventoryFlagsGuard {
    unsigned int saved;
    __forceinline InventoryFlagsGuard(unsigned int bits)
        : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= bits;
    }
    __forceinline ~InventoryFlagsGuard() { g_inventoryFlags = saved; }
};

class GameObject
{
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

namespace EffectPredicates
{
class EffectMatcher
{
public:
    static bool __stdcall IgnoreDeathIs(CGameEffect*, int);
    static int __stdcall AbilityIsInjury(void*, int);
};
}

namespace EffectPredicates
{
class EffectMatcherVector
{
public:
    void PushBackMatcher(void* testFunction, int value, bool flag);
};
}

template <> std::vector<unsigned int>::vector(size_type);

template <> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();

template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

static inline unsigned int* ElementOrDefault(ECBase::ECDynArray<unsigned int>* a, unsigned int i)
{
    if (i < a->InlineSize()) {
        if (!(i < a->InlineSize()))
            _invalid_parameter_noinfo();
        return &a->RawFirst()[i];
    }
    return &ECBase::ECDynArray<unsigned int>::s_default;
}

class CClientItem
{
public:
    char pad[0x70];
    EffectsHolder effects;
};

extern CClientExoApp* g_clientExoApp;

// From src/Scripting/0x00670D40_ScriptCommand_GETPERCEIVEDCREATURELIST.cpp
// FUNCTION: 0x00670D40
int ScriptCommand::GETPERCEIVEDCREATURELIST(int commandId, int argumentCount)
{
    int objectId;
    int mode;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -0x27f;
    ECBase::ECDynArray<unsigned int> list;
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        if (obj->GetCreature() != 0) {
            list = obj->GetCreature()->ForScript_GetPerceivedCreatureList(mode);
        }
    }
    ScriptArray* arr = new ScriptArray(&list);
    if (g_pVirtualMachine->StackPushArray(arr) == 0)
        return -0x27e;
    delete arr;
    return 0;
}

// From src/Scripting/0x00672BA0_ScriptCommand_GETPARTYLIST.cpp
// FUNCTION: 0x00672BA0
int ScriptCommand::GETPARTYLIST(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject((int*)&obj) == 0)
        return -639;
    ECBase::ECDynArray<unsigned int> ids;
    CCPlayer* pl = g_clientExoApp->player;
    if (pl != 0) {
        CCParty* party = pl->party;
        if (party != 0)
            ids = party->activePartyIds;
    }
    ScriptArray* p = new ScriptArray(&ids);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    delete p;
    return 0;
}

// From src/Scripting/0x00672EA0_ScriptCommand_SPLITSTRING.cpp
// FUNCTION: 0x00672EA0
int ScriptCommand::SPLITSTRING(int, int)
{
    ECBase::ECString s;
    ECBase::ECDynArray<ECBase::ECString> parts;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    s.Split((void*)L",", &parts);
    // the parts are not passed on: the result is a new empty string list (copied by ScriptArray and never freed)
    ScriptArray* p = new ScriptArray(new ScriptArray::StringArray());
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    delete p;
    return 0;
}

// From src/Scripting/0x00673630_ScriptCommand_CREATEITEMONOBJECT.cpp
// FUNCTION: 0x00673630
int ScriptCommand::CREATEITEMONOBJECT(int, int argc)
{
    int args[4];
    int result;
    ECBase::ECString resName;
    if (g_pVirtualMachine->StackPopResource(&resName) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject((int*)(unsigned int*)&args[2]) == 0)
        return -639;
    args[0] = 1;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return -639;
    ECBase::ECString tag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    args[1] = 0;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return -639;
    args[3] = 1;
    if (argc >= 6 && g_pVirtualMachine->StackPopInteger(&args[3]) == 0)
        return -639;
    result = DAT_00B5940C;
    if (selfValid == 1 && args[0] > 0) {
        ItemPossessor* p = g_clientExoApp->GetItemPossessorById(args[2]);
        if (p != 0) {
            ECBase::ECDynArray<CCItem*> bc(0);
            bool created;
            {
                CResRef item(resName);
                created = CCItem::CreateItemsFromTemplate(&item, &tag, args[0], &bc);
            }
            if (created) {
                for (unsigned int i = 0; i < bc.size(); ++i) {
                    bool interactive = args[3] != 0;
                    CCItem** e = static_cast<CCItem**>(bc.At(i));
                    (*e)->droppable = interactive;
                }
                unsigned int bits = 0x10;
                if (args[1] != 0)
                    bits = 0x14;
                InventoryFlagsGuard flags(bits);
                p->MoveItemListIn(&bc);
                CCItem* last = bc.Back();
                result = last->CGameObject_data.Get();
                CCObject* obj = g_clientExoApp->GetObjectById(args[2]);
                if (obj != 0 && obj->AsPlaceable() != 0)
                    obj->SetObjectInteractive(1);
            }
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00673940_ScriptCommand_REMOVEEFFECTSBYPARAMETERS.cpp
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
        EffectMatchRule e;
        e.fn = (void*)&EffectMatcher::TypeIs;
        e.value = typeValue;
        e.flag = false;
        matchers.PushBack(&e);
    }
    if (abilityValue > 0) {
        EffectMatchRule e;
        e.fn = (void*)&EffectMatcher::AbilityIs;
        e.value = abilityValue;
        e.flag = false;
        matchers.PushBack(&e);
    }
    if (creatorValue != -1) {
        EffectMatchRule e;
        e.fn = (void*)&EffectMatcher::CreatorIs;
        e.value = creatorValue;
        e.flag = false;
        matchers.PushBack(&e);
    }
    holder->RemoveMatchingEffects(&matchers, false);
    return 0;
}

// From src/Scripting/0x00673AB0_ScriptCommand_REMOVEALLEFFECTS.cpp
// FUNCTION: 0x00673AB0
int ScriptCommand::REMOVEALLEFFECTS(int, int)
{
    EffectMatchRule e;
    int ignoreDeath;
    int injury;
    int objId;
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
                ((EffectPredicates::EffectMatcherVector*)&matchers)
                    ->PushBackMatcher((void*)EffectPredicates::EffectMatcher::IgnoreDeathIs, 0, false);
            if (injury != 0) {
                EffectMatchRule e;
                e.fn = (void*)EffectPredicates::EffectMatcher::AbilityIsInjury;
                e.value = 0;
                e.flag = true;
                matchers.PushBack(&e);
            }
            holder->RemoveMatchingEffects(&matchers, false);
        }
    }
    return 0;
}

// From src/Scripting/0x00674690_ScriptCommand_REMOVEEFFECTSBYCREATOR.cpp
// FUNCTION: 0x00674690
int ScriptCommand::REMOVEEFFECTSBYCREATOR(int, int)
{
    int creator;
    int ability;
    if (g_pVirtualMachine->StackPopObject(&creator) == 0)
        return -639;
    ability = 0;
    if (g_pVirtualMachine->StackPopInteger(&ability) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(creator);
    if (obj != 0) {
        ECBase::ECDynArray<unsigned int>* areaVec = 0;
        CCArea* area = g_clientExoApp->GetAreaById(obj->areaId);
        if (area)
            areaVec = &area->objectIds;
        unsigned i = 0;
        if (areaVec->size() > i) {
            do {
                unsigned* elem = ElementOrDefault(areaVec, i);
                CCObject* o2 = g_clientExoApp->GetObjectById(*elem);
                if (o2 != 0) {
                    EffectMatcherVector matchers((EffectMatcher::Fn)EffectMatcher::CreatorIs, creator, false);

                    if (ability != 0) {
                        EffectMatcher arg;
                        arg.fn = (void*)EffectMatcher::AbilityIs;
                        arg.arg = ability;
                        arg.flag = false;
                        matchers.PushBack(arg);
                    }
                    o2->RemoveMatchingEffects(&matchers, false);
                }
                ++i;
            } while (i < areaVec->size());
        }
    }
    return 0;
}

// From src/Scripting/0x006748E0_ScriptCommand_REMOVEALLITEMVFXS.cpp
// FUNCTION: 0x006748E0
int ScriptCommand::REMOVEALLITEMVFXS(int, int)
{
    int id;
    if (!g_pVirtualMachine->StackPopObject(&id))
        return -639;
    CClientItem* item = (CClientItem*)g_clientExoApp->GetItemById(id);
    if (item) {
        item->effects.immediate = true;
        item->effects.RemoveMatchingEffects(
            &EffectMatcherVector((EffectMatcher::Fn)&EffectMatcher::TypeIs, 4, false), false);
        item->effects.immediate = false;
    }
    return 0;
}
