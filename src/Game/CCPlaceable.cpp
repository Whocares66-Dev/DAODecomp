#include <CCPlaceable.h>
#include <ItemLocation.h>
#include "CCPlaceable.h"
#include "PlaceableStateTable.h" // verified class header (tools/adopt.py)
#include "CRules.h" // verified class header (tools/adopt.py)
#include "SoundManager.h"
#include "Pathfinding/World.h" // verified class header (tools/adopt.py)
#include "CClientExoApp.h"
#include <MessageRegistry.h>
#include <LocString.h>
#include "DisplayFloatyMessage.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "ResRef.h" // verified class header (tools/adopt.py)
#include "CExoGFF.h" // verified class header (tools/adopt.py)
#include "ScriptVariableTable.h"
#include <windows.h>
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "CScriptEvent.h"
#include "CCObject.h"
#include "CGameObject.h"
#include "ItemPossessor.h"
#include "ItemMove.h"
#include "CCItem.h"
#include "AcquireItemMessage.h"
#include "InventoryClosedMessage.h"
#include "CRules.h"  // verified class header (tools/adopt.py)

#define DAOH_NOUNION
#define DAOH_HAS_std_wstring

extern CRules* g_rules;
class C2DASource;
class CCPlaceable;

// keeps its own CCPlaceable: C2352 'CCObject::CanGlow' : illegal call of non-static member function

namespace GUI
{
class GUIFloatyLayer
{
public:
    int AddMessageFloaty(void* object, void* text, int style, unsigned int colour, float duration);
};
}

namespace FloatyLayer
{
GUI::GUIFloatyLayer* Get();
}

struct TagRec {
    int pad0[5];
    int field14;
};

// keeps its own CCPlaceable: C2065 'unk1CC' : undeclared identifier

// Keep the conversion temporary and its member address distinct: VC8 then
// preserves both string stack slots and the address calculation for assignment.
struct TemplateText {
    ECBase::ECString value;
    __forceinline TemplateText(const char* text)
        : value(text)
    {
    }
    __forceinline operator const ECBase::ECString&() const { return value; }
};

static __forceinline bool IsSetAndNotNone(ECBase::ECString& s)
{
    return s.size() != 0 && !s.EqualsNoCase("none");
}

// This header declares a minimal receiver; retain the local complete layout.

inline Messages::Private::MessageHandler::MessageHandler() { }

class CCObjectBase
{
public:
    virtual void vf00();
};
class ItemPossessorBase
{
public:
    virtual void vf00();
};

typedef Messages::Private::MemberFunctionMessageHandler<CCPlaceable, DisplayFloatyMessage,
    &CCPlaceable::HandleMessage_DisplayFloatyMessage>
    DisplayFloatyHandler;

class AIMaster
{
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CCArea;
class PlaceableStateTable;

class CCArea
{
public:
    void VisitCreatures_NoOp();
    char pad0[0x608];
    unsigned char unk608;
};

extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;
struct InventoryFlagRestore {
    unsigned int saved;
    InventoryFlagRestore(unsigned int bits)
        : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= bits;
    }
    ~InventoryFlagRestore() { g_inventoryFlags = saved; }
};
// The exe calls the displaced list's empty out of line (0x0086BEE0).
namespace std
{
template <> bool vector<void*>::empty() const;
}

// From src/Game/0x0067A670_CCPlaceable_BlocksSight.cpp

// FUNCTION: 0x0067A670
int CCPlaceable::BlocksSight()
{
    if (baseType != 1 && baseType != 8)
        return 0;
    return 1;
}

// From src/Game/0x006A4500_CCPlaceable_IsInventoryEmpty.cpp
// FUNCTION: 0x006A4500
bool CCPlaceable::IsInventoryEmpty()
{
    ItemLocation* loc = inventory.Get();
    return loc->ItemLocation::GetItemCount() == 0;
}

// From src/Game/0x0074BB10_CCPlaceable_SetFacingAngle.cpp
// FUNCTION: 0x0074BB10
void CCPlaceable::SetFacingAngle(float angle)
{
    turning = 1;
    targetFacing = angle;
}

// From src/Game/0x0074BCC0_CCPlaceable_DoorBlocks.cpp
// FUNCTION: 0x0074BCC0
bool CCPlaceable::DoorBlocks()
{
    if (active == 1 && stateTable != 0)
        return stateTable->GetBlockVis(state) != 0;
    return false;
}

// From src/Game/0x0074BD70_CCPlaceable_SetIsBodyBag.cpp
// FUNCTION: 0x0074BD70
void CCPlaceable::SetIsBodyBag(int flag)
{
    if (flag != 0) {
        SetVisibilityTarget(0);
        SetVisibilityImmediate(0);
    } else {
        SetVisibilityTarget(1);
        SetVisibilityImmediate(1);
    }
    isBodyBag = flag;
}

// From src/Game/0x0074BDE0_CCPlaceable_SetRoomSeenState.cpp
// FUNCTION: 0x0074BDE0
void CCPlaceable::SetRoomSeenState(int* state)
{
    if (roomSeenState != *state) {
        roomSeenState = *state;
        UpdateGlow();
    }
}

// From src/Game/0x0074C2B0_CCPlaceable_PlayOpenContainerSound.cpp
// FUNCTION: 0x0074C2B0
void CCPlaceable::PlayOpenContainerSound()
{
    unsigned short a = appearance;
    ECBase::ECString s;
    if (g_rules->GetString(0x5d, a, 0x98094859, &s)) {
        SoundManager::Get()->PlayOneShot(&s, 0, false, 0);
    }
}

// From src/Game/0x0074C720_CCPlaceable_GetAction.cpp
// FUNCTION: 0x0074C720
short CCPlaceable::GetAction(unsigned int param_1)
{
    unsigned short result = 0;
    if (stateTable != 0) {
        result = stateTable->GetAction(state, param_1);
        if (result == 4 && plot != 0)
            return 0;
    }
    return result;
}

// From src/Game/0x0074CA70_CCPlaceable_IsRoomInView.cpp
// FUNCTION: 0x0074CA70
bool CCPlaceable::IsRoomInView()
{
    return roomSeenState == 1 ? true : false;
}

// From src/Game/0x0074CC30_CCPlaceable_GetBodyBagPersonalSpace.cpp
// FUNCTION: 0x0074CC30
float CCPlaceable::GetBodyBagPersonalSpace(void* creature)
{
    CacheBodyBagAppearanceType(creature);
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    float out = 0.0f;
    table->GetFloatByRowId(bodyBagAppearanceType, 0xb04db298, &out);
    return out;
}

// From src/Game/0x0074CFC0_CCPlaceable_ForScript_SetLocName.cpp
// FUNCTION: 0x0074CFC0
void CCPlaceable::ForScript_SetLocName(const LocString& locName)
{
    nameAttribute.Set(locName);
    locName.CopyTo(placeableName.GetValueAddress());
    placeableName.NotifyObservers();
}

// From src/Game/0x0074D1B0_CCPlaceable_IsRemovedWhenDead.cpp
// FUNCTION: 0x0074D1B0
bool CCPlaceable::IsRemovedWhenDead()
{
    C2DASource* table = g_rules->gdaStore->FindTable(0x5d);
    bool result = false;
    if (table != 0) {
        int out = 0;
        table->GetIntByRowId(appearance, 0x1deaa1ea, &out);
        result = out != 0;
    }
    return result;
}

// From src/Game/0x0074E5E0_CCPlaceable_StampTrapPatch.cpp
// FUNCTION: 0x0074E5E0
void CCPlaceable::StampTrapPatch()
{
    if ((unsigned int)state < (unsigned int)walkPatches.count) {
        int*& piVar1 = ((int**)walkPatches.data)[state];
        if (piVar1 != 0) {
            int* patch = (int*)*piVar1;
            if (patch != 0) {
                g_clientExoApp->pathfindingWorld->StampPlaceablePatch(
                    (int)CGameObject_data.Get(), areaId, &position, &orientation, patch, 0);
            }
        }
    }
}

// From src/Game/0x0074E640_CCPlaceable_UnstampTrapPatch.cpp
// FUNCTION: 0x0074E640
void CCPlaceable::UnstampTrapPatch()
{
    unsigned int idx = state;
    if (idx < walkPatches.count) {
        int* const volatile* slot = &((int**)walkPatches.data)[idx];
        int* piVar1 = *slot;
        if (piVar1 != 0) {
            void* patch = (void*)*piVar1;
            if (patch != 0) {
                g_clientExoApp->pathfindingWorld->StampPlaceablePatch(
                    CGameObject_data.Get(), areaId, &position, &orientation, patch, 1);
            }
        }
    }
}

// From src/Game/0x0074E8D0_CCPlaceable_HandleMessage_InventoryClosedMessage.cpp
// FUNCTION: 0x0074E8D0
bool CCPlaceable::HandleMessage_InventoryClosedMessage(const ::InventoryClosedMessage&)
{
    HandleEmptiedContainer();
    return true;
}

// From src/Game/0x0074FBC0_CCPlaceable_SnapToCurrentState.cpp
// FUNCTION: 0x0074FBC0
void CCPlaceable::SnapToCurrentState()
{
    ForScript_SetPlaceableState(state, 1);
}

// From src/Game/0x0074FC10_CCPlaceable_ForScript_SetPlaceableActionResult.cpp
// FUNCTION: 0x0074FC10
void CCPlaceable::ForScript_SetPlaceableActionResult(unsigned int param_1, bool param_2, bool param_3)
{
    if (stateTable != 0 && param_2) {
        unsigned short r = stateTable->GetActionResult(state, param_1, param_3);
        if (r != 0xffff) {
            ForScript_SetPlaceableState(r, 0);
        }
    }
    action = 0;
}

// From src/Game/0x007500D0_CCPlaceable_RestoreState.cpp
// FUNCTION: 0x007500D0
void CCPlaceable::RestoreState()
{
    ForScript_SetTrapDetected(trapDetected, 1);
}

// From src/Game/0x00750AE0_CCPlaceable_RegisterMessageHandlers.cpp
// FUNCTION: 0x00750AE0
void CCPlaceable::RegisterMessageHandlers()
{
    CCPlaceable* self = (CCPlaceable*)MessageRegistry::Get();
    self->RegisterHandler_DisplayFloatyMessage();
    self = (CCPlaceable*)MessageRegistry::Get();
    self->RegisterHandler_InventoryClosedMessage();
    self = (CCPlaceable*)MessageRegistry::Get();
    self->RegisterHandler_AcquireItemMessage();
}

// From src/Game/0x00750EB0_CCPlaceable_GetClassInfo.cpp
// FUNCTION: 0x00750EB0
Messages::ClassInfo* CCPlaceable::GetClassInfo()
{
    return (Messages::ClassInfo*)(StaticClassInfo());
}

// From src/Game/0x00750ED0_CCPlaceable_IsPickable.cpp
// FUNCTION: 0x00750ED0
int CCPlaceable::IsPickable()
{
    int result = 1;
    if (interactive != 0) {
        if (roomSeenState == result)
            return result;
    }
    return 0;
}

// From src/Game/0x00750F00_CCPlaceable_SetLocString_0x590.cpp
// FUNCTION: 0x00750F00
void CCPlaceable::SetLocString_0x590(void* record)
{
    unsigned char* r = (unsigned char*)record;
    locString590.resolved = *(unsigned char*)record;
    locString590.stringId = *(int*)(r + 4);
    locString590.text = *(ECBase::ECString*)(r + 8);
    locString590.tlkFlag = *(r + 0x24);
    locString590.hasText = *(r + 0x25);
    locString590.isLiteral = *(r + 0x26);
}

// From src/Game/0x00750F50_CCPlaceable_GetHealth.cpp
// FUNCTION: 0x00750F50
int CCPlaceable::GetHealth()
{
    return health;
}

// From src/Game/0x00750F60_CCPlaceable_GetMaxHealth.cpp
// FUNCTION: 0x00750F60
int CCPlaceable::GetMaxHealth()
{
    return maxHealth;
}

// From src/Game/0x00750F70_CCPlaceable_SetMaxHealth.cpp
// FUNCTION: 0x00750F70
void CCPlaceable::SetMaxHealth(int value)
{
    maxHealth = value;
}

// From src/Game/0x00750F80_CCPlaceable_GetHeight.cpp
// FUNCTION: 0x00750F80
float CCPlaceable::GetHeight(bool unused)
{
    return height;
}

// From src/Game/0x00750F90_CCPlaceable_IsUsableNow.cpp
// FUNCTION: 0x00750F90
bool CCPlaceable::IsUsableNow()
{
    return (stateAnimationPlaying == 0) & interactive;
}

// From src/Game/0x007520E0_CCPlaceable_OnModelReadyCallback.cpp
// FUNCTION: 0x007520E0
void CCPlaceable::OnModelReadyCallback(unsigned int objectId, int failed)
{
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(objectId);
    if (p != 0) {
        p->OnModelReady(failed);
    }
}

// From src/Game/0x0074BCF0_CCPlaceable_CanGlow.cpp
// FUNCTION: 0x0074BCF0
bool CCPlaceable::CanGlow()
{
    return CCObject::CanGlow() ? true : false;
}

// From src/Game/0x0074BE30_CCPlaceable_HandleMessage_DisplayFloatyMessage.cpp
// FUNCTION: 0x0074BE30
bool CCPlaceable::HandleMessage_DisplayFloatyMessage(const ::DisplayFloatyMessage& msg_)
{
    DisplayFloatyMessage* msg = (DisplayFloatyMessage*)&msg_;
    FloatyLayer::Get()->AddMessageFloaty(this, (char*)msg + 8, 4, msg->colour, msg->duration);
    return true;
}

// From src/Game/0x0074BFB0_CCPlaceable_LoadTemplate.cpp
// FUNCTION: 0x0074BFB0
int CCPlaceable::LoadTemplate(ResRef* resref, bool flag, void* tag)
{
    CExoGFF* gff = new CExoGFF(resref, 0x7fc);
    if (gff->unk5C == 0) {
        delete gff;
        {
            ECBase::ECString s;
            ((ResRef*)resref)->ToString(&s);
        }
        return 0;
    }
    unsigned int root;
    gff->GetRootStruct(&root);
    const char* text = ((ResRef*)resref)->ToCString();
    wsA = TemplateText(text);
    this->ReadFields(gff, &root, flag ? 9u : 1u);
    delete gff;
    if (tag != 0 && ((TagRec*)tag)->field14 != 0) {
        this->SetTag(tag);
    }
    return 1;
}

// From src/Game/0x0074D250_CCPlaceable_HasLosMask.cpp
// FUNCTION: 0x0074D250
bool CCPlaceable::HasLosMask()
{
    bool r;
    if (baseType == 1) {
        ScriptVariableTable* sb = (ScriptVariableTable*)((char*)this + 0x2e0);
        if (sb != 0) {
            int key[2];
            key[0] = 0;
            key[1] = 0xc;
            {
                ECBase::ECString s = sb->ForScript_GetLocalString((const ScriptVariableKey*)key);
                r = IsSetAndNotNone(s);
            }
            if (r)
                return true;
        }
    }
    return false;
}

// From src/Game/0x0074E990_CCPlaceable_RegisterHandler_DisplayFloatyMessage.cpp
// FUNCTION: 0x0074E990
void CCPlaceable::RegisterHandler_DisplayFloatyMessage()
{
    DisplayFloatyHandler* h = (DisplayFloatyHandler*)::operator new(0x10);
    if (h != 0) {
        h->DisplayFloatyHandler::MemberFunctionMessageHandler();
        // Store the receiver's two-word member pointer in the handler payload.
        typedef bool (CCPlaceable::*Handler)(const DisplayFloatyMessage&);
        *(Handler*)&h->handlerFn = &CCPlaceable::HandleMessage_DisplayFloatyMessage;
    } else {
        h = 0;
    }
    if ((DisplayFloatyMessage::GetType::s_guard & 1) == 0) {
        DisplayFloatyMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayFloatyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)CCPlaceable::StaticClassInfo(), (unsigned int*)&DisplayFloatyMessage::s_classInfo,
            (unsigned int)h);
}

// From src/Game/0x0074F900_CCPlaceable_RaiseTrapTriggeredEvent.cpp
// FUNCTION: 0x0074F900
void CCPlaceable::RaiseTrapTriggeredEvent(unsigned int objectId, void* position)
{
    UnstampTrapPatch();
    CScriptEvent* ev = new CScriptEvent();
    if (ev) {
        ev->type = 0x10;
        ev->creator = CGameObject_data.Get();
        ev->SetObject(0, objectId);
        ev->SetVector(0, (Math::Vector4f*)position);
        g_clientExoApp->aiMaster->AddEventDeltaTime(
            0, 0, (int)CGameObject_data.Get(), (int)CGameObject_data.Get(), 10, (int)ev);
    }
}

// From src/Game/0x0074F9D0_CCPlaceable_ForScript_SetPlaceableState.cpp
// FUNCTION: 0x0074F9D0
void CCPlaceable::ForScript_SetPlaceableState(int param_1, int param_2)
{
    if (stateTable != 0 && (state != (unsigned short)param_1 || param_2 != 0)) {
        if (baseType == 1)
            doorMoving = 1;
        unsigned int animId = stateTable->GetTransitionAnimation(state, param_1);
        unsigned int animId_00 = stateTable->GetTransitionAnimation(param_1, 0xffff);
        if (param_2 == 0) {
            if (animId != 0) {
                Play(animId, 1.0f, -1.0f, 1);
                if (IsAnimationLooping(animId) == 0)
                    stateAnimationPlaying = 1;
                else if (stateAnimationPlaying != 0)
                    stateAnimationPlaying = 0;
            }
            if (animId_00 != 0)
                SetNextAnimation(animId_00);
        } else {
            if (animId_00 != 0)
                Play(animId_00, 1.0f, -2.0f, 1);
            if (health <= 0 && IsRemovedWhenDead())
                ForScript_DestroyObject(0);
        }
        if (roomId1 != -1 || roomId2 != -1) {
            CCArea* area = GetArea();
            if (area != 0)
                area->unk608 = 1;
        }
        unsigned short oldState = state;
        state = (unsigned short)((int)(unsigned short)param_1 < stateTable->stateCount ? param_1 : 0);
        ApplyWalkPatch(oldState, 1);
        CCArea* a2 = Area();
        if (a2 != 0) {
            UpdateDoorCollision(false);
            ApplyWalkPatch(state, 0);
            if (param_2 == 0)
                a2->VisitCreatures_NoOp();
        }
        unsigned short act0 = stateTable->GetAction(state, 0);
        unsigned short act1 = stateTable->GetAction(state, 1);
        if (act0 == 0 && act1 == 0)
            SetObjectInteractive(0);
        RefreshActionLabels(true);
    }
}

// From src/Game/0x0074FCC0_CCPlaceable_HandleMessage_AcquireItemMessage.cpp
// FUNCTION: 0x0074FCC0
bool CCPlaceable::HandleMessage_AcquireItemMessage(const AcquireItemMessage& msg)
{
    CCItem* item = g_clientExoApp->GetItemById(msg.field_0x4);
    if (item) {
        ItemLocation* holder = item->location;
        InventoryFlagRestore restore(0x400);
        ItemMove result = MoveItemIn(item);
        if (!result.success && !reinterpret_cast<std::vector<void*>&>(result.displaced).empty())
            result.MoveItemsTo(holder);
        return true;
    }
    return false;
}

// From src/Game/0x0074EA10_CCPlaceable_RegisterHandler_InventoryClosedMessage.cpp
// The callback catalog doesn't describe CCPlaceable's multiple inheritance.

namespace Messages
{
class MessageRegistry
{
public:
    void Register(void* staticInfo, void* classInfo, void* handler);
};
}
extern unsigned int DAT_00C1D264; // GameMessage type guard

typedef Messages::Private::MemberFunctionMessageHandler<CCPlaceable, InventoryClosedMessage,
    &CCPlaceable::HandleMessage_InventoryClosedMessage>
    Handler;
template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (CCPlaceable::*Callback)(const InventoryClosedMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &CCPlaceable::HandleMessage_InventoryClosedMessage;
}

// FUNCTION: 0x0074EA10
void CCPlaceable::RegisterHandler_InventoryClosedMessage()
{
    Handler* h = (Handler*)::operator new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
    } else {
        h = 0;
    }
    if ((InventoryClosedMessage::GetType::s_guard & 1) == 0) {
        InventoryClosedMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        InventoryClosedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(StaticClassInfo(), &InventoryClosedMessage::s_classInfo, h);
}

// From src/Game/0x0074CB80_CCPlaceable_GetBodyBagModelName.cpp
// FUNCTION: 0x0074CB80
void CCPlaceable::GetBodyBagModelName(void* out, void* creature)
{
    CacheBodyBagAppearanceType(creature);
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    table->GetStringByRowId(bodyBagAppearanceType, 0xce39bfcd, out);
    ECBase::ECString* s = (ECBase::ECString*)out;
    if (((int*)out)[5] == 0) {
        *s = ECBase::ECString("PLC_BonePile_01_0");
    }
}
