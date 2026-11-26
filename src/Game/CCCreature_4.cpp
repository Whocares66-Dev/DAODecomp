#include "CCCreature.h"
#include "AcquireItemMessage.h"
#include "ItemPossessor.h"
#include "ItemMove.h"
#include "CCItem.h"
#include "CClientExoApp.h"
#include "GUI/GUIManager.h"
#include "GUI/InvokeCallbackMessage.h"
#include "CCCreatureStats.h"
#include "SmartData/Attribute.h"
#include "ItemMove.h"  // verified class header (tools/adopt.py)
#include "MessageRegistry.h"
#include "DropItemMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "CCParty.h"
#include "PartyFollow.h"
#include "ECBase/ECString.h"
#include "SEffectsHolder.h"

namespace GUI {
class GUIFloatyLayer {
public:
    unsigned int AddFloaty(void* owner, int kind);
};
}

namespace FloatyLayer {
GUI::GUIFloatyLayer* Get();
}

class LookAt {
public:
    void SetTargetSlot(int objectId, int slot);
};

class CCCombatData {
public:
    int pad0[0x5C / 4];
    int weaponStyle;   // 0x5C
};

// The exe calls the displaced list's empty out of line (0x0086BEE0).
namespace std {
template<> bool vector<void*>::empty() const;
}

namespace Messages {
bool Send(void* param_1, void* param_2);
}

extern CClientExoApp* g_clientExoApp;
extern int g_inventoryFlags;
struct InventoryFlagRestore { int saved; InventoryFlagRestore(int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; } ~InventoryFlagRestore() { g_inventoryFlags = saved; } };

// The constructor takes the names by address; the caller passes literals, so each is a temporary bound to the
// reference (below the message temporary, not a /GS buffer).

// Supply the missing static member alongside the shared ItemLocation declaration.

// The first CCItem vtable slot is its deleting destructor.
struct ItemDestructionView {
    virtual ~ItemDestructionView();
};





extern CClientExoApp* g_clientExoApp;
extern int g_inventoryFlags;


class InventoryFlagsScope {
public:
    int saved;
    InventoryFlagsScope(int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; }
    ~InventoryFlagsScope() throw() { g_inventoryFlags = saved; }
};

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static unsigned int* StaticClassInfo();
    bool HandleMessage_DropItemMessage(const DropItemMessage& message);
    void RegisterHandler_DropItemMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    CCCreature, DropItemMessage, &CCCreature::HandleMessage> DropItemMessageHandler;

template<> inline DropItemMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const DropItemMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_DropItemMessage;
}

// LTCG: the exe knows these two (0x0069F140, 0x006A7D30) leave ecx alone; their real bodies, visible and out of line,
// give the compiler the same knowledge.
__declspec(noinline) bool CCCreature::InPartyByte() { return unkC95; }
__declspec(noinline) bool CCCreature::IsControlled()
{
    int a = CGameObject_data.Get();
    if (a == g_clientExoApp->GetControlledCreatureId()) return true;
    return false;
}

class PortraitRenderer {
public:
    char pad0[0xd70];
    PortraitRenderer(void* owner);
    void Render(int a, int b, int c);
};

// Supplement method declarations absent from the sparse shared layouts.
// These add no data or virtual slots.


class AnimBase {
public:
    char pad0[0xe8];
    unsigned char easePositionFlag, easeYawFlag, unkEA;
};
class CSSubActionHandler {
public:
    static void PlayEffectOneShotPlaced(CCCreature* creature, int placement, CGameEffect* effect);
};

// The callback receives the SEffectsHolder subobject at owner + 0x70.

// From src/Game/0x0069E4F0_CCCreature_CreateStatsFloaty.cpp
// FUNCTION: 0x0069E4F0
void CCCreature::CreateStatsFloaty()
{
    if (statsFloaty == 0) {
        statsFloaty = FloatyLayer::Get()->AddFloaty(this, 1);
    }
}

// From src/Game/0x0069EAA0_CCCreature_SetLookAtTarget.cpp
// FUNCTION: 0x0069EAA0
void CCCreature::SetLookAtTarget(int id, int slot)
{
    GetLookAt()->SetTargetSlot(id, slot);
}

// From src/Game/0x006A3C30_CCCreature_GetWeaponStyle.cpp
// FUNCTION: 0x006A3C30
int CCCreature::GetWeaponStyle()
{
    CCCombatData* pCVar1 = combatData;
    if (pCVar1 != 0) {
        return pCVar1->weaponStyle;
    }
    return 0;
}

// From src/Game/0x006A70E0_CCCreature_HandleMessage_AcquireItemMessage.cpp
// FUNCTION: 0x006A70E0
bool CCCreature::HandleMessage_AcquireItemMessage(AcquireItemMessage* msg)
{
    CCItem* item = g_clientExoApp->GetItemById(msg->field_0x4);
    if (item != 0)
    {
    GUI::GUIManager::Get()->PlayGUISound(0x12, L"Click");
    InventoryFlagRestore restore(0x424);
    ItemLocation* holder = item->location;
    ItemMove result = MoveItemIn(item);
    if (result.success == 0)
    {
        {
        Messages::Send(&GUI::InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", *result.message.GetText()), g_clientExoApp->guiSystem);
        }
        if (!reinterpret_cast<std::vector<void*>&>(result.displaced).empty())
        {
            result.MoveItemsTo(holder);
        }
    }
    return true;
    }
    return false;
}

// From src/Game/0x006A72E0_CCCreature_HandleMessage_DropItemMessage.cpp
// FUNCTION: 0x006A72E0
bool CCCreature::HandleMessage_DropItemMessage(unsigned int* msg)
{
    CCItem* item = static_cast<CCItem*>(g_clientExoApp->GetItemById(msg[1]));
    if (item != 0)
    {
        InventoryFlagsScope scope(0x400);
        ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, -1);
        if (move.success)
        {
            stats.Get()->UpdateQuickbarUsable();
            CCItem* old = move.item;
            if (old != 0)
            {
                delete reinterpret_cast<ItemDestructionView*>(old);
            }
            return true;
        }
    }
    return false;
}

// From src/Game/0x006AA1B0_CCCreature_RegisterHandler_DropItemMessage.cpp
// FUNCTION: 0x006AA1B0
void Registration::CCCreature::RegisterHandler_DropItemMessage()
{
    DropItemMessageHandler* h = (DropItemMessageHandler*)::operator new(0x10);
    if (h != 0) {
        new (h) DropItemMessageHandler();
    } else {
        h = 0;
    }
    if ((DropItemMessage::GetType::s_guard & 1) == 0) {
        DropItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DropItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), (unsigned int*)&DropItemMessage::s_classInfo, (unsigned int)h);
}

// From src/Game/0x006AA440_CCCreature_PlaceInPartyFormation.cpp
// FUNCTION: 0x006AA440
bool CCCreature::PlaceInPartyFormation(CCCreature *controlled, float *arg)
{
    if (InPartyByte())
    {
        if (!IsControlled())
        {
            unsigned int a = controlled->CGameObject_data.Get();
            unsigned int b = CGameObject_data.Get();
            int slot = GetParty()->GetFollowerSlot(b, a);
            unsigned int c = controlled->CGameObject_data.Get();
            PartyFollow::SlotLocation(c, &controlled->position.x, &controlled->orientation.x,
                                      slot, this, GetArea(), arg, 1);
            return true;
        }
    }
    return false;
}

// From src/Game/0x006AE2D0_CCCreature_UpdatePortrait.cpp
// FUNCTION: 0x006AE2D0
bool CCCreature::UpdatePortrait()
{
    if (portraitRenderer == 0)
    {
        portraitRenderer = new PortraitRenderer(this);
    }
    ApplySavedPortraitSettings();
    portraitRenderer->Render(1, 1, 1);
    return true;
}

// From src/Game/0x006B9170_CCCreature_SEffectsHolder_OnSyncEffectApplied.cpp
// FUNCTION: 0x006B9170
void SEffectsHolder::SEffectsHolder_OnSyncEffectApplied(CGameEffect* effect)
{
    SEffectsHolder* holder = this;
    CDataArrays* arrays = &effect->engineParams;
    unsigned int id = *reinterpret_cast<unsigned int*>((char*)effect + 0x40);
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    ECBase::ECString name("");
    if (creature)
    {
        int creatorId = creature->CGameObject_data.Get();
        int holderId = reinterpret_cast<CCCreature*>((char*)holder - 0x70)->CGameObject_data.Get();
        if (creatorId != holderId && creature->GetSyncTreeName(&name))
        {
            reinterpret_cast<CCCreature*>((char*)holder - 0x70)->ApplyAnimationTree(1, &name, false);
            arrays->SetFlag(1, 1);
        }
    }
    AnimBase* anim = reinterpret_cast<AnimBase*>(holder->GetAnimation());
    if (anim != 0)
    {
        anim->easePositionFlag = 0;
        anim->easeYawFlag = 0;
        anim->unkEA = 0;
    }
    if (arrays->GetInteger(3) == 0)
    {
        CSSubActionHandler::PlayEffectOneShotPlaced(reinterpret_cast<CCCreature*>((char*)holder - 0x70), 0, effect);
    }
    else
    {
        int isHolder = IsHolderCreator(effect);
        if (isHolder != 0)
        {
            SyncRecord* r = reinterpret_cast<SyncAlign*>((char*)holder + 0x6d4)->record;
            SyncAlign* sync = reinterpret_cast<SyncAlign*>((char*)holder + 0x6d4);
            if (r != 0)
            {
                r->dwarfOffset = 1.0f;
            }
            unsigned int partner = SyncPartner(effect);
            int row = *reinterpret_cast<int*>((char*)effect + 0x44);
            sync->SetDwarfOffsetFromTable(0x65, row, partner);
        }
        int animId = effect->GetAnimation();
        CCCreature* owner = reinterpret_cast<CCCreature*>((char*)holder - 0x70);
        typedef void (__thiscall *PlayFn)(CCCreature*, int, float, float, unsigned char);
        reinterpret_cast<PlayFn>((*reinterpret_cast<void***>(owner))[44])(owner, animId, 1.0f, -2.0f, 1);
    }
    arrays->SetFlag(0, 1);
    int v = arrays->GetInteger(0);
    if (v == 1)
    {
        arrays->SetFlag(2, v);
        reinterpret_cast<CCCreature*>((char*)holder - 0x70)->SetControllerInteractionCount(0);
        *((unsigned char*)holder + 0x3b0) = 1;
    }
}
